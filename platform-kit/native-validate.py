#!/usr/bin/env python3
"""Create a native Ελληνικά-C platform-validation evidence report.

This must be run *on the target OS/architecture* against the exact executable being
validated. Cross-compilation or syntax-only target probes are not native validation.
"""
from __future__ import annotations
import argparse, datetime as dt, hashlib, json, os, pathlib, platform, subprocess, sys, tempfile


def run(argv, cwd=None, timeout=60):
    try:
        p=subprocess.run([str(x) for x in argv],cwd=cwd,text=True,encoding='utf-8',errors='replace',capture_output=True,timeout=timeout)
        return p.returncode,p.stdout,p.stderr
    except Exception as e:
        return 127,'',f'{type(e).__name__}: {e}'


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('binary', type=pathlib.Path)
    ap.add_argument('--output', type=pathlib.Path, default=pathlib.Path('PLATFORM-VALIDATION.json'))
    ap.add_argument('--text', type=pathlib.Path, default=pathlib.Path('PLATFORM-VALIDATION.txt'))
    ns=ap.parse_args()
    binary=ns.binary.resolve()
    if not binary.is_file():
        raise SystemExit(f'not a file: {binary}')
    digest=hashlib.sha256(binary.read_bytes()).hexdigest()
    tests=[]
    def check(name, ok, detail=''):
        tests.append({'name':name,'passed':bool(ok),'detail':detail.strip()[:4000]})
        print(('PASS' if ok else 'FAIL'), name)
        return ok

    rc,version,err=run([binary,'--version'])
    check('native executable starts',rc==0,version+err)
    rc,builtin_json,builtin_err=run([binary,'platform','validate','--json'],timeout=180)
    builtin={}
    try: builtin=json.loads(builtin_json)
    except Exception: pass
    check('built-in dependency-free native validator',rc==0 and builtin.get('passed') is True and builtin.get('binary',{}).get('sha256')==digest,builtin_json+builtin_err)
    rc,help_el,err=run([binary,'βοήθεια'])
    check('Greek Unicode command-line arguments',rc==0 and 'Ελληνικά-C' in help_el,help_el+err)
    rc,doctor,err=run([binary,'doctor'])
    check('doctor',rc==0,doctor+err)
    rc,fjson,err=run([binary,'features','--std','c23','--json'],timeout=120)
    features={}
    try: features=json.loads(fjson)
    except Exception: pass
    check('C23 host feature report JSON',rc==0 and isinstance(features,dict) and features.get('schema')==1,fjson+err)

    with tempfile.TemporaryDirectory(prefix='ellinika-native-') as td:
        td=pathlib.Path(td)
        os.environ['ELLINIKA_C_DOCS_DIR']=str(td/'user-docs')
        os.environ['ELLINIKA_C_CACHE_DIR']=str(td/'cache')
        src=td/'native-smoke.c'
        src.write_text('#include <ellinika-c/ελληνικά.h>\nακέραιος κύρια(κενό){ εμφάνισε("native-platform-ok\\n"); επέστρεψε 0; }\n',encoding='utf-8')
        rc,lout,lerr=run([binary,'έλεγχος',src])
        check('Unicode-aware lint on native filesystem',rc==0 and '0 error(s), 0 warning(s)' in lout,lout+lerr)
        exe=td/('native-smoke.exe' if os.name=='nt' else 'native-smoke')
        rc,cout,cerr=run([binary,'μεταγλώττιση',src,'--πρότυπο','c17','--έξοδος',exe],timeout=120)
        check('native compiler bridge using Greek command/options',rc==0,cout+cerr)
        if rc==0:
            rrc,rout,rerr=run([exe])
            check('compiled Ελληνικά-C program executes natively',rrc==0 and 'native-platform-ok' in rout,rout+rerr)
        else:
            check('compiled Ελληνικά-C program executes natively',False,'compile step failed')
        docs=td/'docs'
        rc,dout,derr=run([binary,'docs',docs])
        check('offline HTML documentation export',rc==0 and (docs/'index.html').is_file() and (docs/'theme.js').is_file() and all((docs/lang/page).is_file() for lang in ('en','el') for page in ('tools.html','cpp.html')),dout+derr)
        editor=td/'vim-runtime'
        rc,eout,eerr=run([binary,'editor','vim',editor])
        check('embedded Vim/Neovim editor package export',rc==0 and (editor/'syntax'/'ellinika-c.vim').is_file() and (editor/'indent'/'ellinika-c.vim').is_file() and (editor/'doc'/'ellinika-c.txt').is_file(),eout+eerr)
        editors=td/'editor-packages'
        rc,aeout,aeerr=run([binary,'editor','all',editors])
        check('embedded multi-editor syntax package export',rc==0 and (editors/'kate'/'ellinika-c.xml').is_file() and (editors/'vscode'/'package.json').is_file() and (editors/'sublime'/'Ellinika-C'/'Ellinika-C.sublime-syntax').is_file() and (editors/'textmate'/'Ellinika-C.tmbundle'/'info.plist').is_file(),aeout+aeerr)
        rc,etout,eterr=run([binary,'editor','test','all'],timeout=60)
        check('installed Vim/Neovim runtime self-test',rc==0,etout+eterr)
        project=td/'project'
        rc,pout,perr=run([binary,'έργο',project])
        check('embedded project-continuity export',rc==0 and (project/'START-HERE.txt').is_file() and (project/'PROGRESS.md').is_file(),pout+perr)

    v=version.strip().split()
    ell_version=v[1] if len(v)>=2 else 'unknown'
    report={
        'schema':1,
        'ellinika_c_version':ell_version,
        'generated_utc':dt.datetime.now(dt.timezone.utc).replace(microsecond=0).isoformat().replace('+00:00','Z'),
        'host':{
            'system':platform.system(),
            'release':platform.release(),
            'machine':platform.machine(),
            'python':platform.python_version(),
        },
        'binary':{'sha256':digest,'version_output':version.strip()},
        'features':features,
        'tests':tests,
        'passed':all(t['passed'] for t in tests),
    }
    ns.output.write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    lines=[
        'Ελληνικά-C native platform validation',
        f"Generated: {report['generated_utc']}",
        f"Version: {ell_version}",
        f"Host: {platform.system()} {platform.release()} / {platform.machine()}",
        f"Binary SHA-256: {digest}",'',
    ]
    for t in tests: lines.append(f"{'PASS' if t['passed'] else 'FAIL'}  {t['name']}")
    lines += ['',f"Overall: {'PASS' if report['passed'] else 'FAIL'}",'',
              'Interpretation: this report is evidence for the exact executable hash on the host above.',
              'It does not validate other operating systems, architectures, compilers, or SDK versions.']
    ns.text.write_text('\n'.join(lines)+'\n',encoding='utf-8')
    print(f'Wrote {ns.output}')
    print(f'Wrote {ns.text}')
    return 0 if report['passed'] else 1

if __name__=='__main__':
    raise SystemExit(main())
