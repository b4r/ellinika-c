#!/usr/bin/env python3
"""Validate generated manual navigation, catalog completeness and CLI/man parity."""
from pathlib import Path
from html.parser import HTMLParser
from urllib.parse import urlsplit,unquote
import json,sys,subprocess,re
root=Path(__file__).resolve().parents[1];site=root/'docs/site';man=root/'man'
sys.path.insert(0,str(root/'tools'))
from manual_model import english_summary,sections,slug
from vocabulary import abbreviated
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
    assert all((site/lang/'reference'/slug(e)).is_file() for lang in ('en','el'))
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
    assert e.get('examples'), ('missing paired example',e['c'])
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
guides = json.loads((site.parent/'header-guides.json').read_text(encoding='utf-8'))
assert len(guides) == 31
for header, guide in guides.items():
    assert guide['lesson_symbols'] and all(guide['lesson_'+lang] for lang in ('en','el')), header
    for lang in ('en','el'):
        page = site/lang/'headers'/(header.removesuffix('.h')+'.html')
        assert 'id="practice"' in page.read_text(encoding='utf-8'), page
report['callable_macros_in_scope'] = sum(bool(e.get('callable_macro')) for e in entries)
report['paired_examples_pending_native_execution'] = sum(not x.get('expected_verified') for e in entries for x in e.get('examples',[]))
from html import unescape, escape

# Check the generated reading order and links independently of the catalog.
def edition_page(lang, relative):
    file = site/lang/relative
    html = file.read_text(encoding='utf-8')
    other = 'en' if lang == 'el' else 'el'
    ids = re.findall(r' id="([^"]+)"',html)
    assert len(set(ids)) == len(ids), (file,'duplicate anchor')
    alternate = re.search(r'<a id="language-switch" hreflang="(.*?)" lang="(.*?)" href="(.*?)">',html)
    assert alternate and alternate.groups()[:2] == (other,other),file
    assert (file.parent/alternate[3]).resolve() == site/other/relative, file
    assert f'<link rel="alternate" hreflang="{other}" href="{alternate[3]}">' in html, file
    assert html.count('type="search"') == 1, file
    assert 'manual.css"' in html and 'manual-navigation.js"' in html, file
    headings = re.findall(r'<h([1-6])>',html)
    assert headings[0] == '1' and headings.count('1') == 1, file
    assert all(int(b) <= int(a)+1 for a,b in zip(headings,headings[1:])),file
    sections_on_page = re.findall(r'<section id="([^"]+)">',html)
    if len(sections_on_page)>1:
        for tag in ('aside','details'):
            outline = html.split('<'+tag,1)[1].split('</'+tag+'>',1)[0]
            assert re.findall(r'href="#([^"]+)"',outline) == sections_on_page, file
    # Compare paths in order, ignoring only the destination language.
    targets = [re.sub(r'/(en|el)/','/LANG/',v) for v in pages[file].links]
    blocks = re.findall(r'<pre[^>]*>.*?</pre>',html,re.S)
    symbols = re.findall(r'<(?:h1|code class="alias")>([^<]*)</',html) if relative.parts[0]=='reference' else []
    return (headings,ids,targets,blocks,symbols)

edition_paths = [{p.relative_to(site/lang) for p in (site/lang).rglob('*.html')} for lang in ('en','el')]
assert edition_paths[0] == edition_paths[1]
for relative in sorted(edition_paths[0]):
    assert edition_page('en',relative) == edition_page('el',relative),relative
assert {p.name for p in site.glob('*.html')} == {'index.html','sources.html'}
assert not any((site/name).exists() for name in ('reference','headers','style.css','search.js','community.js'))
landing = (site/'index.html').read_text(encoding='utf-8')
assert all(f'href="{name}.html"' in landing for name in ['en/index','el/index'])
# Old bookmarks use the root URL. It must include the complete manual, with
# paths relative to the export directory, even when opened without JavaScript.
register = (root/'docs/SOURCES.md').read_text(encoding='utf-8')
citations = re.findall(r'\]\((https://[^)]+)\)', register)
assert len(citations) >= 27
for folder in ('', 'en', 'el'):
    file = site/folder/'sources.html'
    html = file.read_text(encoding='utf-8')
    assets = '../' if folder else ''
    edition = '' if folder else 'en/'
    assert f'href="{assets}manual.css"' in html and '<pre' not in html, file
    assert f'action="{edition}search.html"' in html, file
    assert [u for u in pages[file].links if u.startswith('https://')] == citations, file
    assert 'id="standards"' in html and 'id="platform"' in html, file
    if not folder:
        assert 'id="language-switch" hreflang="el" lang="el" href="el/sources.html"' in html
        english = (site/'en/sources.html').read_text(encoding='utf-8')
        assert html.split('<main')[1].split('</main>')[0] == english.split('<main')[1].split('</main>')[0]
report['citations_per_register'] = len(citations)

report['matched_edition_pages'] = len(edition_paths[0])


for lang,other in [('en','el'),('el','en')]:
    type_index = (site/lang/'categories/types.html').read_text(encoding='utf-8')
    total = type_index.count('.html#examples"')
    assert total >= 134
    assert f'({total})</small>' in (site/lang/'language.html').read_text(encoding='utf-8')
    for e in entries:
        if e['kind'] in ('type-alias','typedef-alias','tag-alias') or e['c'] in ('int','char','float','double','long','short','void','pointer'):
            assert 'href="../reference/'+slug(e)+'#examples"' in type_index, (lang,e['c'])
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
            if e.get('short'):
                assert abbreviated(ex['code'],e['greek'],e['short']) in code_blocks, (p,ex['lab'])
            for key in ('stdin','expected'):
                if ex.get(key):
                    assert '<pre class="output">'+escape(ex[key])+'</pre>' in html, (p, key)
        assert 'Found a problem?' not in html and 'Found A Problem?' not in html,(lang,e['id'])
    for page in ('index','language','library','learn','cpp','numbers','standards','tools','sources','search','coverage'):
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
