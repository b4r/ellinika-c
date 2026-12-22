"""Preserve module control lines and, on GCC, build an interface and consumer."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

binary = Path(sys.argv[1]).resolve()
root = Path(__file__).resolve().parents[1]
cxx = os.environ.get('CXX') or 'g++'


def run(*args):
    result = subprocess.run(args,cwd=work,capture_output=True,encoding='utf-8',timeout=90)
    if result.returncode:
        raise AssertionError((args,result.stderr[-1400:]))
    return result.stdout


with tempfile.TemporaryDirectory() as temp:
    work = Path(temp)
    for ext in ('.cppm','.ixx','.cpp'):
        file = work/('demo'+ext)
        file.write_text('export module demo;\nexport int answer(){return 42;}\n', encoding='utf-8')
        converted = run(binary,'translate',file,'--short')
        assert converted.startswith('module;\n#include <ellinika-c/ellinika.hpp>\nexport module demo;')
        assert 'εξ_ον ακ answer()' in converted
        file.write_text('module;\n#include <cstddef>\nexport module test;\nexport import other;\n'
                        'import <vector>;\nexport int n = 42;\n',encoding='utf-8')
        short = run(binary,'translate',file,'--short')
        assert short.startswith('module;\n#include <cstddef>\n#include <ellinika-c/ellinika.hpp>\n')
        assert 'export module test;\nexport import other;\nimport <vector>;' in short
    file = work/'main.cpp'
    file.write_text('int module = 0;\nint import = module;\n',encoding='utf-8')
    assert run(binary,'translate',file,'--short').endswith('ακ module = 0;\nακ import = module;\n')
    print('PASS  C++ module names, header imports and ordinary identifiers')
    if not shutil.which(cxx) or Path(cxx).stem.lower() in ('cl','clang-cl'):
        sys.exit(0)
    compiler = run(cxx,'--version').lower()
    if 'free software foundation' not in compiler or 'clang' in compiler:
        sys.exit(0)
    # First distinguish systems lacking the optional GCC modules implementation.
    probe = work/'probe.cpp'
    probe.write_text('export module probe;\nexport int f(){return 1;}\n',encoding='utf-8')
    flags = [cxx, '-std=c++20','-fmodules-ts']
    if subprocess.run([*flags,'-c','probe.cpp'],cwd=work,capture_output=True,timeout=60).returncode:
        print('SKIP  Host lacks GCC module support')
        sys.exit(0)
    original = work/'plain.cpp'
    original.write_text(run(binary,'cpp','export','--example=en'),encoding='utf-8')
    consumer = work/'consumer.cpp'
    consumer.write_text('import answer;\nint main(){return value()!=42;}\n',encoding='utf-8')
    for style in ('--short','--full'):
        file.write_text(run(binary,'translate',original,style),encoding='utf-8')
        run(*flags,'-DBUILD_INTERFACE','-I'+str(root/'include'),'-c','main.cpp','-o','answer.o')
        run(*flags,'consumer.cpp','answer.o','-o','consumer')
        run(work/('consumer.exe' if os.name=='nt' else 'consumer'))
    print('PASS  GCC module interface translated in both styles and linked to consumer')
