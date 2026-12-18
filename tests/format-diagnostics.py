"""Expect format mismatches to fail at compile time. Never execute bad C."""
from pathlib import Path
import json
import os
import shutil
import subprocess

root = Path(__file__).resolve().parents[1]
aliases = {e['c']: e['greek'] for e in json.loads(
    (root/'docs/catalog.json').read_text(encoding='utf-8'))['entries']}
checks = 0
compilers = ['gcc'] + (['clang'] if os.getenv('ELLINIKA_TEST_CLANG')=='1' else [])
for compiler in compilers:
    if not shutil.which(compiler):
        print(f'SKIP  {compiler} format checks (compiler unavailable)')
        continue
    for greek in (False, True):
        header = 'ellinika-c/ελληνικά.h' if greek else 'stdio.h'
        for symbol, valid, invalid in [('printf', '42', '"wrong type"'), ('scanf', '&n', 'n')]:
            name = aliases[symbol] if greek else symbol
            for arg in (valid, invalid):
                src = (f'#include <{header}>\nint main(void) {{ int n = 0; (void)n; '
                       f'return {name}("%d", {arg}); }}\n')
                result = subprocess.run(
                    [compiler, '-std=c17', '-I'+str(root/'include'), '-Wformat=2',
                     '-Werror=format', '-fsyntax-only', '-x', 'c', '-'],
                    input=src, text=True, capture_output=True, timeout=15)
                if (result.returncode == 0) != (arg == valid):
                    raise AssertionError((compiler, src, result.stderr))
                if arg == invalid and 'format' not in result.stderr.lower():
                    raise AssertionError(result.stderr)
                checks += 1
if not checks:
    raise SystemExit('No compiler for format checks')
print(f'PASS  {checks} format checks including valid controls (compile only)')
