"""Cross-check C++ probes, mode filtering and cached reports on the host."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
tool = Path(sys.argv[1]).resolve()
catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))['cpp']
cxx = os.environ.get('CXX') or next((x for x in ('c++','g++','clang++','cl') if shutil.which(x)),None)
optional = '--optional' in sys.argv
if not cxx and optional:
    print('SKIP  No C++ compiler found')
    sys.exit(0)
if not cxx or not shutil.which(cxx):
    sys.exit('Set CXX to the C++ driver')


def run(*args, expected=0, **overrides):
    p = subprocess.run([tool,*args], cwd=temp, capture_output=True, encoding='utf-8',
                       timeout=240, env={**env,**overrides})
    assert p.returncode == expected, (args, p.returncode, p.stderr, p.stdout[:300])
    return p.stdout


with tempfile.TemporaryDirectory() as temp:
    env = dict(os.environ, ELLINIKA_C_CACHE_DIR=temp, CXX=shutil.which(cxx), CC='missing-c-compiler')
    modes = ('c++17','c++20','c++23')
    supported = json.loads(run('features','--schema'))['properties']['standard_mode']['enum']
    assert all(m in supported for m in modes)
    run('features','--std','c++14',expected=2)
    run('features','--std','c++17',CXX='missing-cpp-compiler',expected=2)
    for mode in modes:
        names = {e['c']:e for e in catalog['entries'] if e.get('header')
                 and e.get('standard','C++17').lower()<=mode}
        guide = run('standards',mode)
        assert all('-> '+name+'  ' in guide for name in names)
        assert ('-> std::expected ' in guide) == (mode=='c++23')
        if optional and mode!='c++17':
            continue
        raw = run('δυνατότητες','--πρότυπο='+mode,'--json','--cache','--save','copy.json')
        report = json.loads(raw)
        assert report['standard_mode']==mode and report['compiler']['mode_supported']
        expected_headers = {h for h,g in catalog['headers'].items() if g['standard'].lower() <= mode}
        assert set(report['headers']) == expected_headers
        assert report['headers']['cassert'] and report['headers']['climits']
        assert len(expected_headers) == {'c++17':83, 'c++20':98, 'c++23':107}[mode]
        assert set(report['api_probes']) == set(names)
        for name, result in report['api_probes'].items():
            assert result['since']==names[name].get('standard','C++17')
            if result['available']:
                assert report['headers'][names[name]['header']]
            elif not optional:
                # Missing recent facilities must agree with an independent
                # compiler invocation. A false negative is a test failure.
                header = names[name]['header']
                if (mode != 'c++23' or names[name].get('standard') != 'C++23'
                        or '--require-all' in sys.argv):
                    raise AssertionError((mode,name))
                code = f'#include <{header}>\nnamespace check {{ using {name}; }}'
                if name == 'std::ranges::iota':
                    code = '#include <algorithm>\n' + code
                check = subprocess.run([cxx,'-std='+mode,'-x','c++','-fsyntax-only','-'],
                                       input=code, capture_output=True, text=True)
                assert check.returncode != 0, (mode,name,check.stderr)
                print('UNAVAILABLE ',name)
        assert report['language_features']['structured bindings']
        assert ('concepts' in report['language_features']) == (mode!='c++17')
        assert ('if consteval' in report['language_features']) == (mode=='c++23')
        assert json.loads((Path(temp)/'copy.json').read_text(encoding='utf-8')) == report
        assert run('features','--std',mode,'--cached', CXX='missing-cpp-compiler') == raw
        print(f"PASS  {mode} probes for {len(names)} names and {len(report['headers'])} headers")
