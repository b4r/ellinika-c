"""Regress contrast of the rendered code palettes, including system dark mode."""
import json
from pathlib import Path
import re

site = Path(__file__).resolve().parents[1]/'docs/site'
css = (site/'manual.css').read_text()
assert css.count('{')==css.count('}')
def palette(selector):
    rules = css.split(selector+' {',1)[1].split('}',1)[0]
    return dict(re.findall(r'--([\w-]+):\s*#([0-9a-f]{6});',rules))

def luminance(rgb):
    values = (int(rgb[i:i+2],16)/255 for i in [0,2,4])
    linear = [v/12.92 if v<=0.04045 else ((v+0.055)/1.055)**2.4 for v in values]
    return sum(c*y for c,y in zip(linear,[0.2126,0.7152,0.0722]))

for theme,selector in [('light',':root'),('dark','html[data-theme=dark]')]:
    colors=palette(selector)
    if theme=='dark':
        assert colors==palette('html[data-theme=system]')
    pairs = [('short','short-bg'),('full','full-bg'),('link','panel'),
             ('text','panel'),('muted','panel'),('link','bg'), ('heading','panel'),
             ('text','warn'),('muted','bg'),('bartext','bar')]
    pairs += [(item,'code') for item in ['kw','str','fn','text','preproc','num','comment']]
    ratios={}
    for fg,bg in pairs:
        low,high=sorted(luminance(colors[c]) for c in [fg,bg])
        ratio=(high+.05)/(low+.05)
        assert ratio>=4.5,(theme,fg,bg,ratio)
        ratios[fg+'/'+bg]=round(ratio,2)
    print('PASS ',theme,json.dumps(ratios))
for lang in ['en','el']:
    html=(site/lang/'headers/tgmath.html').read_text()
    assert '<code class="alias">γενική_ρίζα_σε_διπλή</code>' in html
    assert '<code>ρίζα_δ</code>' in html and '<div class="definition">' in html
    assert 'id="short-forms"' in (site/lang/'learn.html').read_text()
print('PASS  bilingual indexes and abbreviation guide')

# A 100%-wide flex input used to steal width from the translated button.
def rules(selector):
    body = css.split(selector+' {',1)[1].split('}',1)[0]
    return {k.strip():v.strip() for k,v in (part.split(':',1) for part in body.split(';') if ':' in part)}

assert rules('.bar form')['grid-template-columns']=='minmax(0,1fr) max-content'
assert rules('.bar form button')['min-width']=='max-content'
assert rules('.bar input')['min-width']=='0'
assert rules('button,select,.languages a,.languages strong')['white-space']=='nowrap'
assert rules('table')['table-layout']=='fixed'
assert rules('#changelog th:first-child')['width'].startswith('clamp(')
for lang,button in [('en','Search'),('el','Αναζήτηση')]:
    page=(site/lang/'reference/wint-max.html').read_text(encoding='utf-8')
    assert f'<button>{button}</button>' in page
    assert '<th scope="col">' in page and 'εακ_μεγ' in page
    assert '<details class="variant">' in page and 'id="examples"' in page
    assert 'id="type-names"' in (site/lang/'learn.html').read_text(encoding='utf-8')
print('PASS  search sizing, history table and WINT_MAX examples (static)')
