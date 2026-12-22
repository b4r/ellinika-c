"""End-to-end alias, source bridge, lookup and highlighting regressions."""
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unicodedata

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from vocabulary import validate_shorts, abbreviated

binary = root/'build/ellinika-c'
site = root/'docs/site'
entries = json.loads((root/'docs/catalog.json').read_text())['entries']
shorts = [e for e in entries if e.get('short')]
assert len(shorts)==1538
assert sum(e.get('aliasable', True) for e in entries)==1554
validate_shorts(entries)
by_c={e['c']:e for e in entries}
# The format families differ by both case and integer width. Greek folding
# must still distinguish x/X and b/B. Never leave a long usable name stranded.
for e in entries:
    if e.get('aliasable', True) and len(e['greek']) > 10:
        assert e.get('short'), e['c']
formats = set()
for prefix, verb, conversions in [('SCN','διάβ','diouxb'), ('PRI','εμφ','diouxXbB')]:
    for conv in conversions:
        kind = dict(d='10', i='ακ', o='8', u='10α', x='16', X='16κ', b='2', B='2κ')[conv]
        families = [(c+str(n),g+str(n)) for c,g in [('', ''),('FAST','γ'),('LEAST','τ')]
                    for n in (8,16,32,64)] + [('MAX','μεγ'), ('PTR','δ')]
        for c_family, greek_family in families:
            symbol = prefix + conv + c_family
            assert by_c[symbol]['short'] == f'{verb}_{kind}_{greek_family}', symbol
            formats.add(symbol)
assert len(formats) == 196
for lang in ('en','el'):
    guide = (site/lang/'headers/inttypes.html').read_text(encoding='utf-8')
    assert 'id="formats"' in guide and 'scnxfast32.html#examples' in guide
    assert 'διάβ_16_γ32' in guide and 'εμφ_16κ_γ32' in guide

for c,name in [('int','ακ'),('wint_t','εακ'),('WINT_MAX','εακ_μεγ'),('WINT_MIN','εακ_ελ'),('WINT_WIDTH','εακ_πλ')]:
    assert by_c[c]['short']==name
assert abbreviated('ακέραιος αριθμός; /* ακέραιος */ "ακέραιος"','ακέραιος','ακ') == 'ακ αριθμός; /* ακέραιος */ "ακέραιος"'
for name in ['ΗΜ','ύψος-α', 'ημ', 'κενό', 'συν']:
    try:
        validate_shorts(entries + [dict(id='new-entry',greek='νέα_συνάρτηση',short=name,c='new_fn')])
    except ValueError:
        pass
    else:
        raise AssertionError(f'Undetected invalid shorthand {name}')

# Catch mixed words in prose and example identifiers too, including a Latin
# lookalike inside Greek text. The dedicated compatibility field is exempt.
def check_scripts(value):
    if isinstance(value, dict):
        for key, child in value.items():
            if key != 'legacy_greek':
                check_scripts(child)
    elif isinstance(value, list):
        for item in value:
            check_scripts(item)
    elif isinstance(value, str):
        for word in re.findall(r'\w*[\u0370-\u03ff\u1f00-\u1fff]\w*', value):
            assert not any('LATIN' in unicodedata.name(ch, '') for ch in word), word


check_scripts(entries)
for file in ('header-guides.json','diagnostics.json'):
    check_scripts(json.loads((root/'docs'/file).read_text(encoding='utf-8')))
for file in (root/'examples').glob('*.c'):
    check_scripts(file.read_text(encoding='utf-8'))


def run(*args, **kw):
    return subprocess.run(args, text=True, encoding='utf-8', capture_output=True,
                          check=True, timeout=30, **kw).stdout

# Shared tokens such as ^= have separate C and C++ pages. Check the C
# spellings and legacy aliases on their own pages regardless of index order.
rows = json.loads((site/'search-index.json').read_text(encoding='utf-8'))
index = {x['c']:x for x in rows if x['url'].startswith('reference/')}
assert set(index) == set(by_c)
assert any(x['c']=='^=' and 'c++ ^=' in x['aliases'] and x['url'].startswith('cpp/')
           for x in rows)
macros = run('gcc','-std=c23','-I'+str(root/'include'),'-E','-dM','-x','c','-',
             input='#include <ellinika-c/ελληνικά.h>\n')
# GCC may print macro names as universal character names.
macros = re.sub(r'\\[uU]([0-9A-Fa-f]{4,8})',lambda m:chr(int(m[1],16)),macros)
mapping = dict(re.findall(r'^#define (\w+) (\S+)$',macros,re.M))
migrated = [e for e in entries if e.get('legacy_greek')]
assert len(migrated) == 264
assert sum(e.get('aliasable', True) for e in migrated) == 258
assert by_c['^=']['short'] == 'δυφ_αή_α'
assert by_c['^=']['greek'] == 'κατά_μπιτ_αποκλειστικό_ή_ανάθεση'
assert by_c['^=']['legacy_greek'] == 'κατά_bit_αποκλειστικό_ή_ανάθεση'
for bad in ('ακέραιoς', 'λέξη_word', 'латинικό', 'ο\u0301νομα'):
    try:
        validate_shorts([dict(id='new-entry',greek=bad,c='new_fn')])
    except ValueError:
        pass
    else:
        raise AssertionError(f'Undetected invalid full spelling {bad}')
for e in migrated:
    old, full, symbol = e['legacy_greek'], e['greek'], e['c']
    assert old in index[symbol]['aliases']
    if e.get('aliasable',True):
        assert mapping.get(old) == mapping.get(full) == symbol, (old,full,symbol)
    else:
        assert old not in mapping and full not in mapping
    for spelling in (old,full):
        assert run(binary,'show',spelling).startswith(f'{full}  ->  {symbol}\n'), spelling
    for lang in ('en','el'):
        page = (site/lang/index[symbol]['url']).read_text()
        assert '<code>'+old+'</code>' in page and '<code class="alias">'+full+'</code>' in page
for e in shorts:
    g,s,c = e['greek'],e['short'],e['c']
    assert mapping.get(s)==mapping.get(g)==c, (g,s,c)
    assert e.get('examples'), ('missing abbreviated example', c)
    assert s in index[c]['aliases'] and s==index[c]['short']
    for lang in ('en','el'):
        html = (site/lang/index[c]['url']).read_text()
        assert ('Short form' if lang=='en' else 'Σύντομη γραφή') in html
        kind = 'kw' if e['kind'] in ('keyword','operator-alias') else 'fn'
        assert f'<span class="{kind}">{s}</span>' in html, s
        assert html.count('<details class="variant">')==len(e['examples']),s
    assert run(binary,'show',s).startswith(f'{g}  ->  {c}\n'),s

with tempfile.TemporaryDirectory() as td:
    source,dest = Path(td)/'names.c', Path(td)/'out.c'
    source.write_text('#include <ellinika-c/ελληνικά.h>\n' +
                      ''.join(f"{e['greek']} {e['short']}\n" for e in shorts) +
                      '/* αποκ_ε */ "ρίζα_δ" εμφ_δικό\n')
    run(binary,'translate', source,'-o',dest)
    assert dest.read_text().endswith(''.join(f"{e['c']} {e['c']}\n" for e in shorts) +
                                     '/* αποκ_ε */ "ρίζα_δ" εμφ_δικό\n')
    # Compatibility must apply to whole source tokens without changing strings,
    # comments, unrelated names or the six reference-only terms.
    old = [e for e in migrated if e.get('aliasable',True)]
    suffix = '/* κατά_bit_και */ "κατά_bit_και" κατά_bit_και_δικό\n'
    source.write_text(''.join(f"{e['legacy_greek']} {e['greek']}\n" for e in migrated) + suffix)
    run(binary,'translate',source,'-o',dest)
    assert dest.read_text().endswith(''.join(
        f"{e['c']} {e['c']}\n" if e.get('aliasable',True)
        else f"{e['legacy_greek']} {e['greek']}\n" for e in migrated) + suffix)
    source.write_text('\n'.join(e['legacy_greek'] for e in old)+'\n')
    assert '0 warning' in run(binary,'lint',source)
    for spelling in ('greek', 'short', 'legacy_greek'):
        op = by_c['^='][spelling]
        source.write_text('#include <ellinika-c/ελληνικά.h>\n'
                          'ακέραιος κύρια(κενό) { απρόσημος ακέραιος x = 6u; '
                          f'x {op} 3u; επέστρεψε x != 5u; }}\n')
        run(binary,'translate',source,'-o',dest)
        assert 'x ^= 3u' in dest.read_text()
        for path in (source, dest):
            exe = Path(td)/'xor'
            run('gcc','-std=c17','-Wall','-Werror','-I'+str(root/'include'),path,'-o',exe)
            run(exe)
    # Exercise both paths of the documented input check, including translation.
    featured = by_c['SCNxFAST32']
    sample = featured['examples'][0]
    compact = abbreviated(sample['code'], featured['greek'], featured['short'])
    for text, status, expected in [('2a',0,'42\n'),('zz',1,'')]:
        source.write_text(compact.replace('"2a"',f'"{text}"'), encoding='utf-8')
        run(binary,'translate',source,'-o',dest)
        assert 'SCNxFAST32' in dest.read_text() and 'PRIuFAST32' in dest.read_text()
        for path in (source, dest):
            exe = Path(td)/'read-hex'
            run('gcc','-std=c17','-Wall','-Wextra','-Werror','-I'+str(root/'include'),path,'-o',exe)
            result = subprocess.run([exe], capture_output=True, text=True, timeout=5)
            assert (result.returncode, result.stdout) == (status, expected), (path,text)
    for demo,std,out in [('type-names.c','c17','3 1'), ('shorthand.c','c23','3 3 -2 -2')]:
        source.write_text((root/'examples'/demo).read_text())
        run(binary,'translate',source,'-o',dest)
        for path in (source,dest):
            exe=Path(td)/'demo'
            run('gcc','-std='+std,'-Wall','-Wextra','-Wpedantic','-Werror',
                '-I'+str(root/'include'),path,'-lm','-o',exe)
            assert run(exe)==out+'\n'
        assert ('WINT_MAX' if std=='c17' else 'truncl') in run(binary,'explain',source)
    assert 'dsqrt' in run(binary,'search','ΡΙΖΑ_Δ')
print(f'PASS  {len(shorts)} shorthand pairs in headers, CLI lookup, translation, search index and both HTML editions')
