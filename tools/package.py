#!/usr/bin/env python3
"""Deterministic Ελληνικά-C packaging helpers.

The source archive intentionally excludes generated build products. ZIP member
order, timestamps and permission metadata are normalized so repeating the command
on the same source tree produces byte-identical output.
"""
from __future__ import annotations
import argparse, json, os, pathlib, stat, time, zipfile

ROOT=pathlib.Path(__file__).resolve().parents[1]
EXCLUDE_DIRS={'.git','.kiro','.rhizome','ellinika-c-docs','build','release','man','__pycache__'}
EXCLUDE_PREFIXES=('docs/site/',)
EXCLUDE_NAMES={
    'DOCS-EXAMPLE-TEST-OUTPUT.json','PLATFORM-PREFLIGHT.txt','src/generated.inc','PLATFORM-VALIDATION.json','PLATFORM-VALIDATION.txt',
    'PLATFORM-VALIDATION-PYTHON.json','PLATFORM-VALIDATION-PYTHON.txt',
    'REPRODUCIBILITY.json','REPRODUCIBILITY.txt'
}

def source_files(root:pathlib.Path, output:pathlib.Path):
    out_abs=output.resolve()
    files=[]
    for p in root.rglob('*'):
        if not p.is_file():
            continue
        rel=p.relative_to(root).as_posix()
        parts=rel.split('/')
        if any(part in EXCLUDE_DIRS for part in parts[:-1]):
            continue
        if any(rel.startswith(prefix) for prefix in EXCLUDE_PREFIXES):
            continue
        if rel in EXCLUDE_NAMES or rel.endswith(('.pyc','.zip','.tar.gz')):
            continue
        if p.resolve()==out_abs:
            continue
        files.append((rel,p))
    return sorted(files)

def zip_datetime():
    # ZIP cannot represent dates before 1980. SOURCE_DATE_EPOCH may override.
    epoch=int(os.environ.get('SOURCE_DATE_EPOCH','315532800'))
    tm=time.gmtime(max(epoch,315532800))
    return (tm.tm_year,tm.tm_mon,tm.tm_mday,tm.tm_hour,tm.tm_min,tm.tm_sec)

def write_source(root:pathlib.Path, output:pathlib.Path):
    output.parent.mkdir(parents=True,exist_ok=True)
    dt=zip_datetime()
    with zipfile.ZipFile(output,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=9) as z:
        for rel,p in source_files(root,output):
            data=p.read_bytes()
            zi=zipfile.ZipInfo(rel,date_time=dt)
            zi.create_system=3
            mode=0o755 if (p.stat().st_mode & stat.S_IXUSR) else 0o644
            zi.external_attr=(stat.S_IFREG|mode)<<16
            zi.compress_type=zipfile.ZIP_DEFLATED
            zi.flag_bits|=0x800  # UTF-8 names
            z.writestr(zi,data,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
    print(f'Wrote deterministic source archive: {output}')
    print(f'Files: {len(source_files(root,output))}')

def main():
    ap=argparse.ArgumentParser()
    sub=ap.add_subparsers(dest='command',required=True)
    s=sub.add_parser('source',help='create deterministic clean source ZIP')
    s.add_argument('output',type=pathlib.Path)
    s.add_argument('--root',type=pathlib.Path,default=ROOT)
    ns=ap.parse_args()
    if ns.command=='source':
        write_source(ns.root.resolve(),ns.output.resolve())
        return 0
    return 2
if __name__=='__main__':
    raise SystemExit(main())
