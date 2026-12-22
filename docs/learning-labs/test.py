#!/usr/bin/env python3
"""Verify the exact paired sources shown in the reference and header guides."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
import sys
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory

LABS = Path(__file__).resolve().parent
ROOT = LABS.parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from vocabulary import abbreviated


def examples():
    docs = ROOT / 'docs'
    entries = json.loads((docs / 'catalog.json').read_text(encoding='utf-8'))['entries']
    guides = json.loads((docs / 'header-guides.json').read_text(encoding='utf-8'))
    specs = {}
    for entry in entries:
        for ex in entry.get('examples', []):
            name = ex.get('lab')
            if not name or name in specs or 'expected' not in ex:
                raise ValueError(f'Missing or duplicate example metadata for {entry["id"]}: {name}')
            specs[name] = dict(ex, symbol=entry['c'], full=entry['greek'], short=entry.get('short'))
    for header, guide in guides.items():
        name = 'header-' + header.removesuffix('.h')
        if name in specs:
            raise ValueError(f'Duplicate lab: {name}')
        specs[name] = dict(code=guide['source_el'], c_code=guide['source_c'],
                           standard='c23' if header in ('stdbit.h', 'stdckdint.h') else 'c17',
                           required_header=header)
        if "expected" in guide:
            specs[name]["expected"] = guide["expected"]
    for suffix, key in [('-c.c', 'c_code'), ('-el.c', 'code')]:
        found = {p.name.removesuffix(suffix) for p in LABS.glob('*' + suffix)}
        if found != set(specs):
            raise ValueError(f'Unpaired or orphaned {suffix} sources: {sorted(found ^ set(specs))}')
        for name, spec in specs.items():
            source = (LABS / (name + suffix)).read_text(encoding='utf-8')
            if source != spec[key]:
                raise ValueError(f'Stale documentation source: {name}{suffix}')
    return specs


def select_standard(compiler, spec):
    requested = spec.get('standard', 'c17')
    if requested not in ('c23', 'c2y'):
        return requested, None
    header = spec['required_header']
    # Probe the host declaration independently. A programming error in either
    # example after a successful probe is always a hard failure.
    src = (spec.get('feature_macros', '') + f'#include <{header}>\n'
           'int main(void) {\n' + spec.get('probe', '') + '\nreturn 0;\n}\n')
    for candidate in (('c2y',) if requested == 'c2y' else ('c23', 'c2x')):
        probe = subprocess.run([compiler, '-std='+candidate, '-Werror', '-x', 'c',
                                '-fsyntax-only', '-'], input=src.encode(),
                               capture_output=True, timeout=20)
        if probe.returncode == 0:
            return candidate, None
    lines = probe.stderr.decode(errors='replace').splitlines()
    return None, next((line for line in lines if 'error:' in line), ' '.join(lines[:2]))


# Separate, opt-in tests of the exact printed examples on older GCC hosts.
# Never inject adapters into probes, the compiler, installed headers or native runs.
ADAPTERS = {
    'math': {f+s for f in ('compoundn','rootn','rsqrt','pown','powr') for s in ('','f','l')},
    'rotate': {'stdc_rotate_'+d+s for d in ('left','right')
               for s in ('','_uc','_us','_ui','_ul','_ull')},
    'memory': {'free_sized','free_aligned_sized','memalignment','memset_explicit'},
    'decimal': {'llquantexp','quantize','quantum','samequantum'} |
               {p+f for p in ('d32','d64') for f in ('add','sub','mul','div','sqrt','fma')},
}


def check(compiler, name, spec, with_adapters=False, shorts=False, translator=None):
    standard, reason = select_standard(compiler, spec)
    adapter = None
    if standard is None:
        if with_adapters:
            adapter = next((k for k, names in ADAPTERS.items() if spec.get('symbol') in names), None)
        if not adapter:
            return f'{compiler}:{name} unavailable: {reason}'
        standard = 'c23'
    env = dict(os.environ, LC_ALL='C', TZ='UTC')
    for key in spec.get('environment_unset', []):
        env.pop(key, None)
    fallback = False
    if spec.get('annex_k'):
        # Determine which output to expect independently of the program.
        probe = subprocess.run([compiler, '-std='+standard, '-x', 'c', '-E', '-P', '-'],
            input=b'#define __STDC_WANT_LIB_EXT1__ 1\n#include <string.h>\n'
                  b'#ifdef __STDC_LIB_EXT1__\nANNEX_K_ENABLED\n#endif\n',
            capture_output=True, check=True, timeout=20)
        fallback = b'ANNEX_K_ENABLED' not in probe.stdout.splitlines()
    outputs = {}
    variants = ['c','el']
    if shorts and spec.get('short'):
        variants.append('short')
    translations = {'to-english': ('el', '--to', 'english'),
                    'to-greek': ('c', '--full'), 'to-short': ('c', '--short')}
    if translator:
        variants.extend(translations)
    for flavour in variants:
        source = LABS / f'{name}-{flavour}.c'
        with TemporaryDirectory() as tmp:
            work = Path(tmp)
            extra = []
            if adapter:
                header = work / 'test-only.h'
                symbol = spec['symbol']
                header.write_text(f'#include "{adapter}.h.inc"\n#define {symbol} lab_{symbol}\n')
                extra = ['-iquote', str(ROOT/'tests/gcc-labs'), '-include', str(header)]
            if flavour=='short':
                source = work / (name+'-short.c')
                source.write_text(abbreviated(spec['code'], spec['full'], spec['short']),encoding='utf-8')
            if flavour in translations:
                origin, *flags = translations[flavour]
                source = work / f'{name}-{flavour}.c'
                subprocess.run([translator, 'translate', LABS / f'{name}-{origin}.c',
                                *flags, '-o', source], check=True, timeout=30)
                translated = source.read_text(encoding='utf-8')
                if ('ellinika-c/' in translated) != (origin == 'c'):
                    raise RuntimeError(f'{source}: unexpected headers for {flavour}')
            exe = work / 'program' 
            cmd = [compiler, '-std='+standard, '-O1', '-Wall', '-Wextra', '-Wpedantic',
                   '-Werror', *extra, '-I'+str(ROOT/'include'), str(source), '-lm', '-pthread',
                   '-o', str(exe)]
            build = subprocess.run(cmd, capture_output=True, timeout=30, cwd=work)
            if build.returncode:
                raise RuntimeError(f'{compiler} {source}: {build.stderr.decode(errors="replace")}')
            run = subprocess.run([str(exe)], input=spec.get('stdin', '').encode(),
                                 capture_output=True, timeout=8, cwd=work, env=env)
        if run.returncode:
            raise RuntimeError(f'{compiler} {source}: exit {run.returncode}, stderr={run.stderr!r}')
        outputs[flavour] = run.stdout, run.stderr
        if 'expected' in spec:
            accepted = [spec['expected'], *spec.get('alternate_stdout', [])]
            if spec.get('annex_k'):
                accepted = [spec['alternate_stdout'][0] if fallback else spec['expected']]
            if run.stdout not in [s.encode() for s in accepted]:
                raise RuntimeError(f'{compiler} {source}: {run.stdout!r} outside {accepted!r}')
        if spec.get('stderr_prefix') and not run.stderr.startswith(spec['stderr_prefix'].encode()):
            raise RuntimeError(f'Stderr mismatch {name}: {run.stderr!r}')
    if any(v != outputs['c'] for v in outputs.values()):
        raise RuntimeError(f'Paired output mismatch for {compiler}: {name}: {outputs}')
    return dict(compiler=compiler, standard=standard, name=name, paired=True,
                adapter=adapter, annex_k_unavailable=fallback, native_probe_error=reason, short_checked='short' in variants,
                translations_checked=len(translations) if translator else 0,
                expected_checked='expected' in spec, output=outputs['c'][0].decode(errors='replace'))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--compilers', nargs='+', default=['gcc'])
    parser.add_argument('--translate-with', type=Path, help='also compile and run translations of both sources')
    parser.add_argument('--shorts', action='store_true', help='also run the abbreviated Greek versions')
    parser.add_argument('--gcc-adapters', action='store_true',
                        help='test unsupported examples using separate test-only GCC adapters')
    parser.add_argument('--jobs', type=int, default=min(4, os.cpu_count() or 1))
    parser.add_argument('--require-all', action='store_true', help='fail on any unavailable compiler or feature')
    parser.add_argument('--output', type=Path, default=ROOT/'DOCS-EXAMPLE-TEST-OUTPUT.json')
    args = parser.parse_args()
    if args.gcc_adapters and args.compilers != ['gcc']:
        parser.error('--gcc-adapters uses the gcc driver only')
    translator = args.translate_with.resolve() if args.translate_with else None
    specs = examples()
    skipped, results = [], []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for compiler in args.compilers:
            if not shutil.which(compiler):
                skipped.append(f'{compiler} not available')
                continue
            jobs = [pool.submit(check, compiler, k, specs[k], args.gcc_adapters, args.shorts, translator) for k in sorted(specs)]
            for job in jobs:
                value = job.result()
                (skipped if isinstance(value, str) else results).append(value)
    if not results:
        raise SystemExit('No examples executed. No validation claim.')
    adapted = sum(bool(x['adapter']) for x in results)
    unavailable_k = sum(x['annex_k_unavailable'] for x in results)
    short_runs = sum(x['short_checked'] for x in results)
    translations = sum(x['translations_checked'] for x in results)
    status = 'PASS_WITH_SKIPS' if skipped else 'PASS_WITH_ADAPTERS' if adapted else 'PASS_WITH_FALLBACKS' if unavailable_k else 'PASS'
    summary = dict(status=status, source_pairs=len(specs), paired_checks=len(results),
                   native_pairs=len(results)-adapted-unavailable_k, adapter_pairs=adapted,
                   annex_k_fallback_pairs=unavailable_k,
                   shorthand_runs=short_runs,
                   program_compilations=2*len(results)+short_runs+translations,
                   translation_runs=translations,
                   translation_output_checks=sum(x['translations_checked'] for x in results if x['expected_checked']),
                   shorthand_output_checks=sum(x['short_checked'] and x['expected_checked'] for x in results),
                   expected_output_checks=2*sum(x['expected_checked'] for x in results),
                   skipped=skipped, compilers=args.compilers)
    args.output.write_text(json.dumps(dict(summary=summary, results=results),
                                      ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print(json.dumps(summary, ensure_ascii=False, indent=2))
    if args.gcc_adapters and skipped:
        raise SystemExit('Not all examples were exercised with GCC.')
    if args.require_all and (skipped or adapted or unavailable_k):
        raise SystemExit('Strict validation requires all requested compilers and interfaces.')


if __name__ == '__main__':
    main()
