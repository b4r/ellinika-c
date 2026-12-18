"""Verify one native build, run it outside the checkout and package it for Actions."""
import argparse
import gzip
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import tarfile
import tempfile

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
            if not (edition/'index.html').is_file() or len(pages) != len(catalog['entries']):
                raise ValueError(f'Incomplete {lang} manual ({len(pages)} entries)')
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('system', choices=['linux','macos','windows'])
    parser.add_argument('arch', choices=['amd64','arm64'])
    args = parser.parse_args()
    build = ROOT/'build'
    binary = build/('ellinika-c.exe' if args.system == 'windows' else 'ellinika-c')
    verify_machine(binary, args.system, args.arch)
    smoke(binary, args.system, args.arch)
    archive = build/f'ellinika-c-{args.system}-{args.arch}.tar.gz'
    # Do not publish local account names, paths, IDs or file timestamps.
    with archive.open('wb') as raw, gzip.GzipFile(
            filename='', mode='wb', fileobj=raw, mtime=0, compresslevel=6) as gz:
        with tarfile.open(fileobj=gz, mode='w') as out:
            for path, mode in ((binary, 0o755), (ROOT/'LICENSE', 0o644)):
                info = tarfile.TarInfo(path.name)
                info.mode = mode
                info.size = path.stat().st_size
                with path.open('rb') as stream:
                    out.addfile(info, stream)
    digest = hashlib.sha256(archive.read_bytes()).hexdigest()
    print(f'{digest}  {archive.name}')
    if os.environ.get('GITHUB_STEP_SUMMARY'):
        with open(os.environ['GITHUB_STEP_SUMMARY'], 'a', encoding='utf-8') as summary:
            summary.write(f'**{archive.name}** · SHA-256 `{digest}`\n')


if __name__ == '__main__':
    main()
