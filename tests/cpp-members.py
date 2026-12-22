"""Member method translations are explicit. Test both receiver syntaxes."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

tool = Path(sys.argv[1]).resolve()
root = Path(__file__).resolve().parents[1]
catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
methods = catalog['cpp']['members']
driver = os.environ.get('CXX') or next((c for c in ('c++','g++','clang++','cl') if shutil.which(c)), None)


def run(*args, expected=0):
    p = subprocess.run(args,cwd=work,capture_output=True,encoding='utf-8',timeout=90)
    assert p.returncode == expected, (args,p.stdout[-300:],p.stderr[-1000:])
    return p.stdout


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    source = work/'source.cpp'
    target = work/'result.cpp'
    # Call site detection is deliberately lexical. Avoid unrelated variables,
    # qualified data members, indexed expressions, comments and raw literals.
    suffix = '''other.push_back(1); obj.v.size(); a[v].size(); *ptr; x->p->end();
const char *s = R"x(v.push_back(2))x"; // v.empty()
'''
    calls = ''.join(f'v.{m["c"]}(); p->{m["c"]}();\n' for m in methods)
    source.write_text(calls+suffix,encoding='utf-8')
    default = run(tool,'translate',source,'--short')
    assert calls in default and 'ellinika_members' not in default
    for style,key,flag in [('--short','short','--μέλη=v,p'),('--full','greek','--members=v,p')]:
        translated = run(tool,'translate',source,flag,style)
        assert translated.count('#include <ellinika-c/ellinika_members.hpp>') == 1
        for m in methods:
            assert f'v.{m[key]}(); p->{m[key]}();' in translated
            assert '.'+m['c'] in run(tool,'cpp','.'+m[key])
        assert suffix.splitlines()[0] in translated
        assert 'R"x(v.push_back(2))x"; // v.empty()' in translated
        target.write_text(translated,encoding='utf-8')
        assert run(tool,'translate',target,'--to','english') == calls+suffix
    for invalid in ('','v,',',v','3obj','a,,b','a.b','x()'):
        run(tool,'translate',source,'--members='+invalid,expected=2)
    run(tool,'translate',work/'a.c','--members=x',expected=2)
    source.write_text('v.πρόσθεσε(42);\n',encoding='utf-8')
    assert run(tool,'translate',source,'--to','english') == source.read_text(encoding='utf-8')
    sample = root/'examples/cpp-members.cpp'
    english = run(tool,'translate',sample,'--to','english')
    source.write_text(english,encoding='utf-8')
    assert 'v.push_back(40);' in english and 'ellinika-c/' not in english
    print('PASS ',len(methods),'method pairs with explicit receivers, pointers and untouched names')
    if not driver and '--optional' in sys.argv:
        sys.exit(0)
    for code in [english,sample.read_text(encoding='utf-8'),
                 run(tool,'translate',source,'--members','v','--short'),
                 run(tool,'translate',source,'--members','v','--full')]:
        target.write_text(code,encoding='utf-8')
        exe = work/('demo.exe' if os.name=='nt' else 'demo')
        run(tool,'compile',target,'-o',exe)
        assert run(exe)=='42\n'
    print('PASS  C++ member example in four spellings')
    demos = catalog['cpp']['member_examples']
    run(tool,'cpp','.unknown_method','--example',expected=1)
    for key, meta in demos.items():
        sample = root/'examples'/f'cpp-method-{key}.cpp'
        original = sample.read_text(encoding='utf-8')
        plain = run(tool,'translate',sample,'--to','english')
        assert 'ellinika-c/' not in plain
        source.write_text(plain,encoding='utf-8')
        flag = '--members=' + meta['receivers']
        short = run(tool,'translate',source,flag,'--short')
        full = run(tool,'translate',source,flag,'--full')
        for m in methods:
            if m['example_id'] != key:
                continue
            assert '.' + m['c'] + '(' in plain, (key,m)
            assert '.' + m['greek'] + '(' in full, (key,m)
            assert '.' + m['short'] + '(' in short, (key,m)
            assert run(tool,'cpp','.'+m['c'],'--example') == original
            assert run(tool,'cpp','.'+m['greek'],'--example=el') == original
            assert run(tool,'συνσυν','.'+m['short'],'--παράδειγμα=en') == plain, key
        mode = meta['standard'].lower()
        if '--optional' in sys.argv and mode != 'c++17':
            check = subprocess.run([tool,'compile',source,'--std',mode,'-o',exe],
                                   cwd=work,capture_output=True,timeout=90)
            if check.returncode:
                print('SKIP  Host lacks support for',key,mode)
                continue
        for code in (plain,original,short,full):
            target.write_text(code,encoding='utf-8')
            run(tool,'compile',target,'--std',mode,'-o',exe)
            assert run(exe) == meta['expected'], key
    print('PASS  C++ member examples, CLI lookup and both translation directions')
