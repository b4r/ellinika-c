#!/usr/bin/env python3
"""Check same-source/same-toolchain Ελληνικά-C build reproducibility."""
from __future__ import annotations
import argparse, datetime as dt, hashlib, json, os, pathlib, shutil, subprocess, tempfile

EXCLUDE_DIRS={'.git','build','release','include','man','editor','docs/site','__pycache__'}
EXCLUDE_FILES={'src/generated.inc','PLATFORM-VALIDATION.json','PLATFORM-VALIDATION.txt','REPRODUCIBILITY.json','REPRODUCIBILITY.txt'}

def ignore(src,names):
    p=pathlib.Path(src)
    out=[]
    for n in names:
        q=p/n
        try: rel=q.relative_to(SOURCE).as_posix()
        except Exception: rel=n
        if n in EXCLUDE_DIRS or rel in EXCLUDE_DIRS or rel in EXCLUDE_FILES or n.endswith('.pyc'): out.append(n)
    return out

def sha(path:pathlib.Path): return hashlib.sha256(path.read_bytes()).hexdigest()

def run(cmd,cwd,env):
    p=subprocess.run(cmd,cwd=cwd,env=env,text=True,encoding='utf-8',errors='replace',capture_output=True)
    if p.returncode:
        raise RuntimeError(f"{' '.join(cmd)} failed in {cwd}\n{p.stdout}\n{p.stderr}")
    return p.stdout+p.stderr

def main():
    global SOURCE
    ap=argparse.ArgumentParser()
    ap.add_argument('--source',type=pathlib.Path,default=pathlib.Path('.'))
    ap.add_argument('--output',type=pathlib.Path,default=pathlib.Path('REPRODUCIBILITY.json'))
    ap.add_argument('--text',type=pathlib.Path,default=pathlib.Path('REPRODUCIBILITY.txt'))
    ns=ap.parse_args(); SOURCE=ns.source.resolve()
    env=os.environ.copy();env['PYTHONDONTWRITEBYTECODE']='1';env.setdefault('LC_ALL','C.UTF-8')
    with tempfile.TemporaryDirectory(prefix='ellinika-c-repro-') as td:
        base=pathlib.Path(td); roots=[]
        for label in ('A','B'):
            dst=base/f'build-{label}'
            shutil.copytree(SOURCE,dst,ignore=ignore)
            run(['make','clean'],dst,env);run(['make'],dst,env);roots.append(dst)
        rels=['build/ellinika-c','src/generated.inc','editor/manifest.json','editor/vim/manifest.json','editor/kate/manifest.json','editor/vscode/manifest.json','editor/sublime/Ellinika-C/manifest.json','editor/textmate/Ellinika-C.tmbundle/manifest.json','docs/site/index.html']
        artifacts=[];passed=True
        for rel in rels:
            a,b=(r/rel for r in roots)
            same=a.read_bytes()==b.read_bytes();passed &= same
            artifacts.append({'path':rel,'sha256_a':sha(a),'sha256_b':sha(b),'identical':same})
        cc=subprocess.run([env.get('CC','cc'),'--version'],text=True,encoding='utf-8',errors='replace',capture_output=True).stdout.splitlines()
        py=subprocess.run([env.get('PYTHON','python3'),'--version'],text=True,encoding='utf-8',errors='replace',capture_output=True).stdout.strip() or subprocess.run([env.get('PYTHON','python3'),'--version'],text=True,capture_output=True).stderr.strip()
        report={
            'schema':1,
            'generated_utc':dt.datetime.now(dt.timezone.utc).replace(microsecond=0).isoformat().replace('+00:00','Z'),
            'scope':'same source bytes, same host/toolchain/environment, two independent clean directories',
            'compiler':cc[0] if cc else 'unknown',
            'python':py,
            'artifacts':artifacts,
            'passed':bool(passed),
        }
    ns.output.write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    lines=['Ελληνικά-C reproducible-build check',f"Generated: {report['generated_utc']}",f"Scope: {report['scope']}",f"Compiler: {report['compiler']}",f"Python: {report['python']}",'']
    for x in artifacts: lines.append(f"{'PASS' if x['identical'] else 'FAIL'}  {x['path']}  {x['sha256_a']}")
    lines += ['',f"Overall: {'PASS' if passed else 'FAIL'}",'', 'This proves reproducibility only within the stated same-toolchain/environment scope; it is not a claim that different compilers/OS versions emit identical binaries.']
    ns.text.write_text('\n'.join(lines)+'\n',encoding='utf-8')
    print('\n'.join(lines))
    return 0 if passed else 1
if __name__=='__main__': raise SystemExit(main())
