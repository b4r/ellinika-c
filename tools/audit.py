#!/usr/bin/env python3
"""Print the same maintainer coverage audit used by the generated manual."""
from __future__ import annotations
import json, pathlib, sys
ROOT=pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
import build

data=json.loads((ROOT/'docs'/'catalog.json').read_text(encoding='utf-8'))
cov=build.coverage(data)
aliases=sum(e.get('aliasable',True) for e in data['entries'])
docs=len(data['entries'])-aliases
headers=len({e.get('header') for e in data['entries'] if e.get('header')})
print(f"Ελληνικά-C {data['project']['version']}")
aliases=sum(1 for e in data['entries'] for name in build.spellings(e))
print(f"entries: {len(data['entries'])} ({aliases} aliases, {docs} docs-only)")
print(f"headers represented: {headers}/{len(build.C23_HEADERS)}")
diag=build.load_diagnostics(); build.validate_diagnostics(diag)
print(f"diagnostic teaching rules: {len(diag.get('rules',[]))}")

evo=cov.get('standard_evolution',{})
if evo:
    print('standard evolution audits:')
    print(f"  C11 major changes: {evo['c11']['documented']}/{evo['c11']['total']}")
    print(f"  C17 major edition changes: {evo['c17']['major_edition_changes']}; incorporated DRs: {evo['c17']['documented']}/{evo['c17']['total']}")
    print(f"  C23 major changes: {evo['c23']['documented']}/{evo['c23']['total']}")
    print(f"  C23 lifecycle: removed {evo['c23_lifecycle_removed']['documented']}/{evo['c23_lifecycle_removed']['total']}; deprecated {evo['c23_lifecycle_deprecated']['documented']}/{evo['c23_lifecycle_deprecated']['total']}")
for label,key in [('C23 keywords','keywords'),('conditional keywords','conditional_keywords'),('preprocessor','preprocessor')]:
    x=cov[key]
    print(f"{label}: {x['covered']}/{x['total']}")
    if x['missing']: print('  missing: '+', '.join(x['missing']))

print("primary header audits:")
for h,obj in cov.get('major_headers',{}).items():
    mark=' OK' if not obj['missing'] else ''
    print(f"  {h}: {obj['covered']}/{obj['total']}{mark}")
    if obj['missing']: print('    missing: '+', '.join(obj['missing']))

if cov.get('conditional_header_audits'):
    print('conditional / opt-in header audits:')
    for h,profiles in cov['conditional_header_audits'].items():
        for label,obj in profiles.items():
            mark=' OK' if not obj['missing'] else ''
            print(f"  {h} [{label}]: {obj['covered']}/{obj['total']}{mark}")
            if obj['missing']: print('    missing: '+', '.join(obj['missing']))
