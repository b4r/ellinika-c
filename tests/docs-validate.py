#!/usr/bin/env python3
"""Validate generated manual navigation, catalog completeness and CLI/man parity."""
from pathlib import Path
from html.parser import HTMLParser
from urllib.parse import urlsplit,unquote
import json,sys,subprocess,re
root=Path(__file__).resolve().parents[1];site=root/'docs/site';man=root/'man'
sys.path.insert(0,str(root/'tools'))
from manual_model import english_summary,sections,slug
class Links(HTMLParser):
    def __init__(self):super().__init__();self.links=[];self.ids=set()
    def handle_starttag(self,tag,attrs):
        attrs=dict(attrs);self.ids.update([attrs['id']] if 'id' in attrs else [])
        self.links.extend(attrs[key] for key in ('href','src') if attrs.get(key))
pages={}
for p in site.rglob('*.html'):
    parser=Links();parser.feed(p.read_text());pages[p.resolve()]=parser
broken=[];count=0
for p,parser in pages.items():
    for link in parser.links:
        u=urlsplit(link)
        if u.scheme or u.netloc:continue
        dest=(p.parent/unquote(u.path)).resolve() if u.path else p
        count+=1
        if not dest.exists() or (u.fragment and dest in pages and unquote(u.fragment) not in pages[dest].ids):broken.append((str(p.relative_to(site)),link))
entries=json.loads((root/'docs/catalog.json').read_text())['entries']
assert len({e['id'] for e in entries})==len(entries)
assert all(english_summary(e) and re.search(r'[\u0370-\u03ff]',e['summary_el']) and e['summary_el'] != e['summary_en'] for e in entries), 'Incomplete bilingual summary'
for e in entries:
    assert (site/'reference'/slug(e)).is_file()
    assert (man/('ellinika-c-'+slug(e)[:-5]+'.7')).is_file()
report={'entries':len(entries),'english_summary_present':sum(bool(english_summary(e)) for e in entries),'greek_summary_present':sum(bool(re.search(r'[\u0370-\u03ff]',e['summary_el'])) for e in entries),'explicit_declarations':sum(bool(e.get('c_declaration')) for e in entries),'paired_examples':sum(bool(ex.get('c_code') and ex.get('code')) for e in entries for ex in e.get('examples',[])),'expected_output_declared':sum(bool(ex.get('expected_verified') or ex.get('expected')) for e in entries for ex in e.get('examples',[])),'html_pages':len(pages),'local_links_checked':count,'broken_links':broken}

# PHP-inspired localized editions must be symmetric and locally navigable.
from build import roff_escape
by_name = {e['c']: e for e in entries}
for edition, names in {
    'C90': ['HUGE_VAL', 'wchar_t'],
    'C95': ['wcslen'],
    'C99': ['snprintf', 'round', '#pragma STDC FENV_ACCESS', '#pragma STDC FP_CONTRACT'],
    'C11': ['CMPLX', 'CMPLXF', 'CMPLXL'],
    'POSIX (conditional extension)': ['strnlen', 'wcsnlen'],
    'C2y (draft)': ['stdc_rotate_right', 'stdc_rotate_left_uc'],
}.items():
    for name in names:
        assert by_name[name]['standard'] == edition, (name, edition)
assert len({slug(e).casefold() for e in entries}) == len(entries), 'Duplicate reference paths'
for e in entries:
    for field in ('summary', 'history', 'notes', 'warning', 'portability', 'returns', 'exercises'):
        assert bool(e.get(field+'_en')) == bool(e.get(field+'_el')), (e['id'], field)
    path = man / ('ellinika-c-' + slug(e)[:-5] + '.7')
    rendered = path.read_text(encoding='utf-8')
    for label, body in sections(e):
        assert '.SH "' + roff_escape(label) + '"' in rendered, (path, label)
        for line in body.splitlines():
            assert r'\&' + roff_escape(line) + '\n' in rendered, (path, label, line)
    if e.get('aliasable', True) and e.get('c_declaration'):
        assert e['greek'] in e['syntax'] and e['c'] in e['c_declaration'], e['id']
    if e.get('aliasable', True) and e['kind'] in ('type-alias','macro-alias') and not e.get('c_declaration'):
        assert '(...)' not in e['syntax'] and e['greek'] in e['syntax'], e['id']
    for ex in e.get('examples', []):
        assert ex.get('why_en') and ex.get('why_el') and ex.get('lab'), e['id']
        if e.get('aliasable', True):
            assert e['greek'] in ex['code'] and e['c'] in ex['c_code'], ex['lab']
        if not ex.get('expected_verified'):
            assert all(ex.get('expected_scope_'+l) for l in ('en','el')), ex['lab']
report['callable_macros_in_scope'] = sum(bool(e.get('callable_macro')) for e in entries)
report['paired_examples_pending_native_execution'] = sum(not x.get('expected_verified') for e in entries for x in e.get('examples',[]))
from html import unescape, escape

for lang,other in [('en','el'),('el','en')]:
    for e in entries:
        p=site/lang/'reference'/slug(e)
        html=p.read_text(encoding='utf-8')
        assert f'<html lang="{lang}"' in html,(lang,e['id'])
        assert f'hreflang="{other}"' in html and f'../../{other}/reference/{slug(e)}' in html,(lang,e['id'])
        assert 'id="description"' in html and 'id="community"' in html,(lang,e['id'])
        assert 'id="coverage"' not in html and 'Translation pending.' not in html and 'Εκκρεμεί μετάφραση.' not in html, (lang,e['id'])
        for field, anchor in [('warning', 'warnings'), ('returns', 'returns'), ('portability', 'portability')]:
            assert (f'id="{anchor}"' in html) == bool(e.get(field+'_'+lang)), (lang,e['id'],field)
        code_blocks = [unescape(re.sub(r'</?span[^>]*>', '', v)) for v in re.findall(
            r'<pre class="code"><code>(.*?)</code></pre>', html, re.S)]
        for ex in e.get('examples', []):
            assert ex['code'] in code_blocks and ex['c_code'] in code_blocks, (p,ex['lab'])
            for key in ('stdin','expected'):
                if ex.get(key):
                    assert '<pre class="output">'+escape(ex[key])+'</pre>' in html, (p, key)
        assert 'Found a problem?' not in html and 'Found A Problem?' not in html,(lang,e['id'])
    for page in ('index','language','library','learn','standards','tools','sources','search','coverage'):
        assert (site/lang/(page+'.html')).exists(),(lang,page)
report['localized_entries_per_language']={lang:len(list((site/lang/'reference').glob('*.html'))) for lang in ('en','el')}
report['localized_coverage']=json.loads((site/'manual-coverage.json').read_text(encoding='utf-8'))

for lang, coverage in report['localized_coverage'].items():
    assert coverage['entries_with_no_presence_gaps'] == len(entries), (lang,coverage)
    assert not any(coverage['fields_missing'].values()), (lang,coverage)
    assert report['localized_entries_per_language'][lang] == len(entries)
print(json.dumps(report,ensure_ascii=False,indent=2))
assert not broken,'Broken local links or anchors'
for symbol in ('malloc','printf','strtol','atomic_load','scanf','cnd_timedwait','wcsnlen','rootn','ckd_add','va_copy'):
    out=subprocess.check_output([root/'build/ellinika-c','show',symbol],text=True)
    e=next(e for e in entries if e['c']==symbol)
    for label,body in sections(e):assert label in out and body in out,(symbol,label)
print('PASS: CLI and man reference resources generated; HTML navigation valid.')
