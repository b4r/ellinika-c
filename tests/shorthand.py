"""End-to-end alias, source bridge, lookup and highlighting regressions."""
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from vocabulary import validate_shorts

binary = root/'build/ellinika-c'
site = root/'docs/site'
entries = json.loads((root/'docs/catalog.json').read_text())['entries']
shorts = [e for e in entries if e.get('short')]
assert len(shorts)==854
assert sum(e.get('aliasable', True) for e in entries)==1543
validate_shorts(entries)
for name in ['ΗΜ','ύψος-α', 'ημ', 'κενό', 'συν']:
    try:
        validate_shorts(entries + [dict(id='new-entry',greek='νέα_συνάρτηση',short=name,c='new_fn')])
    except ValueError:
        pass
    else:
        raise AssertionError(f'Undetected invalid shorthand {name}')

def run(*args, **kw):
    return subprocess.run(args, text=True, encoding='utf-8', capture_output=True,
                          check=True, timeout=30, **kw).stdout

index = {x['c']:x for x in json.loads((site/'search-index.json').read_text())}
macros = run('gcc','-std=c23','-I'+str(root/'include'),'-E','-dM','-x','c','-',
             input='#include <ellinika-c/ελληνικά.h>\n')
# GCC may print macro names as universal character names.
macros = re.sub(r'\\[uU]([0-9A-Fa-f]{4,8})',lambda m:chr(int(m[1],16)),macros)
mapping = dict(re.findall(r'^#define (\w+) (\w+)$',macros,re.M))
for e in shorts:
    g,s,c = e['greek'],e['short'],e['c']
    assert mapping.get(s)==mapping.get(g)==c, (g,s,c)
    assert s in index[c]['aliases'] and s==index[c]['short']
    for lang in ('en','el'):
        html = (site/lang/index[c]['url']).read_text()
        assert ('Short form' if lang=='en' else 'Σύντομη γραφή') in html
        assert f'<span class="fn">{s}</span>' in html, s
    assert run(binary,'show',s).startswith(f'{g}  ->  {c}\n'),s

with tempfile.TemporaryDirectory() as td:
    source,dest = Path(td)/'names.c', Path(td)/'out.c'
    source.write_text('#include <ellinika-c/ελληνικά.h>\n' +
                      ''.join(f"{e['greek']} {e['short']}\n" for e in shorts) +
                      '/* αποκ_ε */ "ρίζα_δ" εμφ_δικό\n')
    run(binary,'translate', source,'-o',dest)
    assert dest.read_text().endswith(''.join(f"{e['c']} {e['c']}\n" for e in shorts) +
                                     '/* αποκ_ε */ "ρίζα_δ" εμφ_δικό\n')
    source.write_text((root/'examples/shorthand.c').read_text())
    run(binary,'translate',source,'-o',dest)
    for path in (source,dest):
        exe=Path(td)/'demo'
        run('gcc','-std=c23','-Wall','-Wextra','-Wpedantic','-Werror',
            '-I'+str(root/'include'),path,'-lm','-o',exe)
        assert run(exe)=='3 3 -2 -2\n'
    assert 'truncl' in run(binary,'explain',source)
    assert 'dsqrt' in run(binary,'search','ΡΙΖΑ_Δ')
print(f'PASS  {len(shorts)} shorthand pairs in headers, CLI lookup, translation, search index and both HTML editions')
