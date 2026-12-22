"""Verify one native build, run it outside the checkout and package it for Actions."""
import argparse
import gzip
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import tarfile
import tempfile
import shutil
import zipfile

ROOT = Path(__file__).resolve().parents[1]


def verify_machine(binary, system, arch):
    """Check the file header independently of runner labels and CPU emulation."""
    with binary.open('rb') as f:
        header = f.read(64)
        if system == 'linux':
            # ELF64, little endian
            magic = header[:6] == b'\x7fELF\x02\x01'
            machine = struct.unpack_from('<H', header, 18)[0]
            expected = {'amd64': 62, 'arm64': 183}
        elif system == 'macos':
            # Thin 64-bit Mach-O
            magic = header[:4] == b'\xcf\xfa\xed\xfe'
            machine = struct.unpack_from('<I', header, 4)[0]
            expected = {'amd64': 0x01000007, 'arm64': 0x0100000c}
        else:
            f.seek(struct.unpack_from('<I', header, 60)[0])
            magic = header[:2] == b'MZ' and f.read(4) == b'PE\0\0'
            machine = struct.unpack('<H', f.read(2))[0]
            expected = {'amd64': 0x8664, 'arm64': 0xaa64}
    if not magic or machine != expected[arch]:
        raise ValueError(f'{binary} is not a {system}/{arch} executable (machine {machine:#x})')


def verify_musl(binary, arch):
    """Distinguish a static musl link from both dynamic and static glibc builds."""
    info = subprocess.check_output(
        ['readelf', '-W', '-l', '-d', binary], env={**os.environ, 'LC_ALL': 'C'},
        encoding='utf-8')
    if 'INTERP' in info or '(NEEDED)' in info:
        raise ValueError(f'{binary} requires a runtime loader or shared libraries')
    # A static ELF header alone cannot identify libc. Check the actual archive
    # members selected by GNU ld from the native musl-dev package.
    cpu = {'amd64': 'x86_64', 'arm64': 'aarch64'}[arch]
    link_map = binary.with_suffix('.map').read_text(encoding='utf-8')
    libraries = set(re.findall(r'(\S*/libc[.]a)\(', link_map))
    if not libraries or any(not name.endswith(f'/{cpu}-linux-musl/libc.a')
                            for name in libraries):
        raise ValueError(f'Expected static musl for {arch}, found {sorted(libraries)}')
    print(f'PASS  static musl ({arch}), no ELF interpreter or shared dependencies')


def smoke(binary, system, arch):
    catalog = json.loads((ROOT/'docs/catalog.json').read_text(encoding='utf-8'))
    version = catalog['project']['version']
    cpu = 'x86_64' if arch == 'amd64' else arch
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)

        def run(*args):
            result = subprocess.run(args, cwd=work, stdout=subprocess.PIPE,
                                    encoding='utf-8', check=True, timeout=180)
            return result.stdout.strip()

        identity = run(binary, '--version')
        if identity != f'ellinika-c {version} ({system}/{cpu})':
            raise ValueError(f'Unexpected target or version: {identity}')
        print(identity, flush=True)
        if 'dsqrt' not in run(binary, 'show', 'ρίζα_δ'):
            raise ValueError('Greek shorthand lookup failed')
        run(binary, 'docs', 'manual')
        for lang in ('el','en'):
            edition = work/'manual'/lang
            pages = list((edition/'reference').glob('*.html'))
            if len(pages) != len(catalog['entries']) or any(
                    not (edition/page).is_file() for page in ('cpp.html','numbers.html','index.html')):
                raise ValueError(f'Incomplete {lang} manual ({len(pages)} entries)')
            header_pages = list((edition/'cpp-headers').glob('*.html'))
            if len(header_pages)!=107 or not (edition/'cpp-members.html').is_file():
                raise ValueError(f'Incomplete C++ header or method guides in {lang}')
        # Only the compiler bridge can supply these headers in this directory.
        source = """#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
ακέραιος κύρια(κενό) { εμφ("%d\\n", 6 * 7); επέστρεψε 0; }
"""
        (work/'sample.c').write_text(source, encoding='utf-8')
        program = 'sample.exe' if system == 'windows' else 'sample'
        run(binary, 'compile', 'sample.c', '--std', 'c17', '-o', program)
        if run(work/program) != '42':
            raise ValueError('Compiled sample produced unexpected output')
        print('PASS  target, Greek lookup, embedded manuals and C17 compiler bridge')
        # The tested executable delegates to the runner's native C++ driver.
        for name in ('cpp-namespace', 'cpp-numbers', 'cpp-mixed'):
            run(binary, 'compile', ROOT/'examples'/(name+'.cpp'), '-o', program)
            if run(work/program) != ('1 2 3 4' if name == 'cpp-mixed' else '42'):
                raise ValueError(f'{name} produced unexpected output')
        run(binary, 'compile', ROOT/'examples/cpp-members.cpp', '-o', program)
        if run(work/program) != '42':
            raise ValueError('Greek method calls failed')
        print('PASS  C++17 namespace, method calls and numeric literals')
        source = ROOT/'examples/cpp-lib-span.cpp'
        run(binary, 'lint', source)
        if 'std::span' not in run(binary, 'explain', source):
            raise ValueError('Missing C++20 name in explanation')
        audit = json.loads(run(binary, 'portability', source, '--std', 'c++20', '--json'))
        if audit['target_standard'] != 'c++20' or audit['issues']:
            raise ValueError('Incorrect C++20 portability result')
        if run(binary, 'cpp', 'std::span', '--example') != source.read_text(encoding='utf-8').strip():
            raise ValueError('Missing standalone Greek example')
        if 'std::span' not in run(binary, 'cpp', 'std::span', '--example=en'):
            raise ValueError('Missing standalone C++ example')
        print('PASS  C++ source analysis')
        for src, ext, expected in [('sample.c', '.c', '42'),
                                   (ROOT/'examples/cpp-mixed.cpp', '.cpp', '1 2 3 4')]:
            plain, greek = 'plain'+ext, 'greek'+ext
            run(binary, 'translate', src, '--to', 'english', '-o', plain)
            run(binary, 'translate', plain, '--short', '-o', greek)
            if 'ellinika-c/' in (work/plain).read_text(encoding='utf-8') or \
                    'κύρια' not in (work/greek).read_text(encoding='utf-8'):
                raise ValueError(f'Translation did not switch vocabulary for {src}')
            for path in (plain, greek):
                run(binary, 'compile', path, '-o', program)
                if run(work/program) != expected:
                    raise ValueError(f'{path} produced unexpected output')
        print('PASS  C and C++ translation in both directions')



def package_binary(build, system, arch, members):
    """Write one native release asset with fixed metadata and root-level names."""
    stem = f'ellinika-c-{system}-{arch}'
    if system == 'windows':
        archive = build / (stem + '.zip')
        with zipfile.ZipFile(archive, 'w') as out:
            for path, name, mode in members:
                # A new ZipInfo fixes the timestamp at the ZIP epoch and avoids
                # carrying local paths, Windows attributes or extended fields.
                info = zipfile.ZipInfo(name)
                info.create_system = 3
                info.external_attr = (0o100000 | mode) << 16
                info.compress_type = zipfile.ZIP_DEFLATED
                with path.open('rb') as src, out.open(info, 'w') as dest:
                    shutil.copyfileobj(src, dest)
        return archive

    archive = build / (stem + '.tar.gz')
    with archive.open('wb') as raw, gzip.GzipFile(
            filename='', mode='wb', fileobj=raw, mtime=0, compresslevel=6) as gz:
        with tarfile.open(fileobj=gz, mode='w') as out:
            for path, name, mode in members:
                info = tarfile.TarInfo(name)
                info.mode = mode
                info.size = path.stat().st_size
                with path.open('rb') as stream:
                    out.addfile(info, stream)
    return archive


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('system', choices=['linux','linux-musl','macos','windows'])
    parser.add_argument('arch', choices=['amd64','arm64'])
    args = parser.parse_args()
    build = ROOT/'build'
    musl = args.system == 'linux-musl'
    system = 'linux' if musl else args.system
    exe = 'ellinika-c.exe' if system == 'windows' else 'ellinika-c'
    binary = build/('ellinika-c-musl' if musl else exe)
    verify_machine(binary, system, args.arch)
    members = [(binary, exe, 0o755), (ROOT/'LICENSE', 'LICENSE', 0o644)]
    if musl:
        verify_musl(binary, args.arch)
        members.append((Path('/usr/share/doc/musl/copyright'), 'musl-COPYRIGHT', 0o644))
    smoke(binary, system, args.arch)
    archive = package_binary(build, args.system, args.arch, members)
    digest = hashlib.sha256(archive.read_bytes()).hexdigest()
    print(f'{digest}  {archive.name}')
    if os.environ.get('GITHUB_STEP_SUMMARY'):
        with open(os.environ['GITHUB_STEP_SUMMARY'], 'a', encoding='utf-8') as summary:
            summary.write(f'**{archive.name}** · SHA-256 `{digest}`\n')


if __name__ == '__main__':
    main()
