"""Check standalone CLI example export against every C and C++ source pair."""
from pathlib import Path
import json
import os
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from cpp_vocabulary import entries
from cpp_manual import plain_example
from localized_manual import TOKEN

tool = Path(sys.argv[1]).resolve()
catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
env = dict(os.environ, CC='missing-cc', CXX='missing-cxx')


def run(*args, expected=0):
    p = subprocess.run([tool,*args], cwd=temp, capture_output=True,
                       encoding='utf-8', timeout=30, env=env)
    assert p.returncode == expected, (args,p.returncode,p.stderr)
    return p.stdout


with tempfile.TemporaryDirectory() as temp:
    for row in catalog['entries']:
        example = row['examples'][0]
        for arg, key in [('--example','code'), ('--example=en','c_code')]:
            assert run('show', row['c'], arg) == example[key], (row['c'], key)
    aliases = entries(catalog)
    for row in aliases:
        key = row['example_id']
        source = (root/'examples'/f'cpp-lib-{key}.cpp').read_text(encoding='utf-8')
        assert run('cpp', row['c'], '--example') == source, row['c']
        assert run('συνσυν', row['greek'], '--παράδειγμα=en') == plain_example(catalog,aliases,TOKEN,source), row['c']
    # Every mapped library name must survive both Greek spelling choices,
    # including C++23 examples skipped by an older standard library.
    path = Path(temp)/'roundtrip.cpp'
    ns = catalog['cpp']['namespace']
    def translated(code, *flags):
        path.write_text(code, encoding='utf-8')
        return run('translate',path,*flags)

    def body(code):
        # The translator can add direct includes for transitively visible names.
        return '\n'.join(line for line in code.splitlines() if not line.startswith('#include ')).strip()

    programs = {}
    for entry in aliases:
        if not entry.get('header'):
            continue
        key = entry['example_id']
        if key not in programs:
            greek = (root/'examples'/f'cpp-lib-{key}.cpp').read_text(encoding='utf-8')
            source = plain_example(catalog,aliases,TOKEN,greek)
            variants = {style:translated(source,flag) for style,flag in
                        [('short','--short'), ('greek','--full')]}
            for code in (greek,*variants.values()):
                assert body(translated(code,'--to','english')) == body(source), key
            programs[key] = variants
        for style,code in programs[key].items():
            assert ns[style]+'::'+entry[style] in code, (entry['c'],style)
    print(f'PASS  C++ library translations for {len(programs)} programs without a compiler')
    assert run('cpp','τυπική_βιβλιοθήκη::έξ_κ','--example') == run('cpp','std::cout','--example=el')
    for args in [('show','malloc','--example=xx'), ('cpp','std::span','--example='),
                 ('show','printf','--bogus'), ('cpp','int','--example','--example')]:
        assert not run(*args, expected=2)
    for name in ('PRIx32','PRIX32','PRIxFAST64','PRIXFAST64'):
        assert run('show', name).splitlines()[0].endswith('->  '+name)
    assert not run('cpp','τυπ::','--example',expected=1)
    assert not run('show','missing-name','--example',expected=1)
    print(f"PASS  exported examples for {len(catalog['entries'])} C and {len(aliases)} C++ names, both directions")
