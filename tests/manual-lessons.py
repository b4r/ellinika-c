#!/usr/bin/env python3
"""Run the exact programs shown in the localized learning chapters."""
from pathlib import Path
from tempfile import TemporaryDirectory
import os, shutil, subprocess, sys
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from manual_lessons import guides_for
cases=[]
list(guides_for('en',lambda s:'',lambda *a:'',lambda *a:'',lambda *a:'',lambda *a:cases.append(a)))
greek=[]
list(guides_for('el',lambda s:'',lambda *a:'',lambda *a:'',lambda *a:'',lambda *a:greek.append(a)))
assert cases==greek,'English/Greek tutorial example drift'
assert cases
count=0
compilers = ['gcc'] + (['clang'] if os.getenv('ELLINIKA_TEST_CLANG')=='1' else [])
for compiler in compilers:
    if not shutil.which(compiler):
        print(f'SKIP {compiler}: not installed');continue
    with TemporaryDirectory() as td:
        work=Path(td)
        for name,c,el,expected in cases:
            for lang,src in [('c',c),('el',el)]:
                file=work/(name+'-'+lang+'.c');file.write_text(src,encoding='utf-8');exe=work/'program'
                subprocess.run([compiler,'-std=c17','-Wall','-Wextra','-Wpedantic','-Werror','-I'+str(root/'include'),str(file),'-o',str(exe)],check=True,timeout=20)
                got=subprocess.check_output([exe],cwd=work,env=dict(os.environ,LC_ALL='C'),timeout=8)
                assert got==expected.encode(),(compiler,name,lang,got,expected)
                count+=1
assert count>0
print(f'PASS: localized learning examples ({len(cases)} paired lessons, {count} compilations and exact stdout checks)')
