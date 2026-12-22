"""Generate separate, offline, PHP-manual-inspired English and Greek editions.

The canonical catalog remains the only symbol database. Missing prose is disclosed,
not replaced with a mechanically generated claim of technical completeness.
"""
from collections import defaultdict, Counter
from pathlib import Path
import html, json, posixpath, re
from manual_model import slug
from vocabulary import abbreviated

ROOT = Path(__file__).resolve().parents[1]
LANGS = ('en', 'el')
CAT_EN = dict(zip('concepts language preprocessor expressions constants types functions'.split(),
                  ['Core concepts','Language and keywords','Preprocessor','Expressions and operators','Constants','Types','Functions and entry point']))
CAT_EN.update({'library/'+k:v for k,v in zip('io files memory process algorithms conversion random strings characters math complex fenv limits integers locale variadic signals nonlocal time wide unicode atomic threads bits checked diagnostics numeric util'.split(),
    ['Input and output','Files and streams','Memory management','Program and environment','Algorithms','Conversions','Pseudorandom numbers','Strings and bytes','Characters','Mathematics','Complex arithmetic','Floating-point environment','Numeric limits','Integers and formatting','Locale','Variadic arguments','Signals','Nonlocal jumps','Time','Wide characters and strings','Unicode characters','Atomic operations','Threads','Bit operations (C23)','Checked integer arithmetic (C23)','Diagnostics','Numeric utilities','General utilities'])})
EXTRA_EL={'library/numeric':'Αριθμητικές βοηθητικές λειτουργίες','library/util':'Γενικές βοηθητικές λειτουργίες'}
KINDS={'function-alias':('Function','Συνάρτηση'),'macro-alias':('Macro','Μακροεντολή'),'type-alias':('Type','Τύπος'),'constant-alias':('Constant','Σταθερά'),'keyword':('Keyword','Λέξη-κλειδί'),'function-macro':('Function-like macro','Μακροεντολή με ορίσματα'),'preprocessor-token':('Preprocessor token','Σύμβολο προεπεξεργαστή'),'concept':('Concept','Έννοια'),'operator-alias':('Operator','Τελεστής'),'function-or-macro-alias':('Function or macro','Συνάρτηση ή μακροεντολή'),'header-reference':('Header','Κεφαλίδα'),'typedef-alias':('Type alias','Ψευδώνυμο τύπου'),'preprocessor-concept':('Preprocessor concept','Έννοια προεπεξεργαστή'),'conditional-keyword':('Conditional keyword','Λέξη-κλειδί υπό προϋποθέσεις'),'tag-alias':('Tag','Ετικέτα τύπου'),'predefined-macro':('Predefined macro','Προκαθορισμένη μακροεντολή'),'entry-point':('Entry point','Σημείο εισόδου'),'pragma':('Pragma','Οδηγία pragma')}

def esc(x): return html.escape(str(x or ''),quote=True)
def inline(x): return re.sub(r'`([^`]+)`',r'<code>\1</code>',esc(x))
def catfile(k): return 'categories/'+k.replace('/','-')+'.html'
def headerfile(h): return 'headers/'+h.removesuffix('.h')+'.html'
def choose(lang,en,el): return en if lang=='en' else el
def paragraph(text): return '<p>'+inline(text)+'</p>' if text else ''
# Syntax highlighting is lexical only; it does not attempt to parse or translate C.
TOKEN=re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|^[ \t]*#(?:if|elif)\b|^[ \t]*#[^\n]*|(?<!\w)(?:0[xX][0-9a-fA-F]+(?:\.[0-9a-fA-F]*)?(?:[pP][+-]?\d+)?|0[bB][01]+|(?:\d+\.?\d*|\.\d+)(?:[Ee][+-]?\d+)?)(?:[dD][fFdDlL]|[uUlLfF]*)\b|[^\W\d]\w*',re.M)

def source_register(lang):
    """Render the register's Markdown subset with matching cross-language anchors."""
    source = ROOT/'docs'/choose(lang, 'SOURCES.md', 'SOURCES.el.md')
    # Both translations use this section order so a language change keeps the topic.
    topics = ('standards', 'structure', 'compatibility', 'library', 'corrections',
              'unicode', 'platform')
    def rich(text):
        # Escape all source text before adding markup. Only HTTPS links are allowed.
        return re.sub(r'\[([^\[\]<>]+)\]\((https://[^\s()<>]+)\)',
                      r'<a href="\2">\1</a>', inline(' '.join(text.splitlines())))

    title, *blocks = re.split(r'\n\s*\n', source.read_text(encoding='utf-8').strip())
    if not title.startswith('# '):
        raise ValueError(f'Missing title in {source}')
    body = []
    count = 0
    for block in blocks:
        if block.startswith('## '):
            if count:
                body.append('</section>')
            body.append(f'<section id="{topics[count]}"><h2>{esc(block[3:])}</h2>')
            count += 1
        elif block.startswith('### '):
            body.append(f'<h3>{esc(block[4:])}</h3>')
        elif block.startswith('- '):
            items = block[2:].split('\n- ')
            body.append('<ul>'+''.join(f'<li>{rich(item)}</li>' for item in items)+'</ul>')
        else:
            body.append(f'<p>{rich(block)}</p>')
    if count != len(topics):
        raise ValueError(f'Update the source register topics for {source}')
    body.append('</section>')
    return title[2:], '\n'.join(body)


def generate(data,site):
    entries=data['entries']; cats=data['categories']; groups=defaultdict(list); headers=defaultdict(list)
    names={}; ids={e['id']:e for e in entries}; kinds={e['greek'] for e in entries if e['kind'] in ('keyword','conditional-keyword','operator-alias')} | {e['c'] for e in entries if e['kind'] in ('keyword','conditional-keyword')}
    for e in entries:
        names.setdefault(e['c'],e); groups[e['category']].append(e)
        if e.get('header'): headers[e['header']].append(e)
        if e.get('aliasable',True): names.setdefault(e['greek'],e)
        if e.get('short'):
            names[e['short']] = e
            if e['greek'] in kinds:
                kinds.add(e['short'])
    for g in [*groups.values(),*headers.values()]:g.sort(key=lambda e:(e['c'].casefold(),e['id']))
    guides=json.loads((ROOT/'docs/header-guides.json').read_text(encoding='utf-8'))
    from cpp_manual import render as cpp_guide
    from cpp_reference import write_reference
    from cpp_coverage import c_counterparts
    from cpp_vocabulary import member_path
    counterparts = c_counterparts(data)
    from number_manual import render as number_guide
    cpp_names = {e[k] for e in [data['cpp']['namespace'], *data['literals']] for k in ('greek', 'short')}
    cpp_names.update(word for m in data['cpp']['members'] for word in (m['greek'], m['short']))
    for entry in data['cpp']['entries']:
        words = {entry['c'].split('::')[-1], entry['greek'], entry.get('short', '')}
        (cpp_names if entry.get('header') else kinds).update(words)
    def highlight(code, qualified=None):
        ns = data['cpp']['namespace']['short']
        prefix = ns + '::'
        def repl(m):
            if qualified and m.group() in qualified and code[:m.start()].endswith(prefix):
                member = qualified[m.group()]
                return (f'<span class="fn" data-long="{esc(member["greek"])}" '
                        f'data-short="{esc(member["short"])}">{esc(m.group())}</span>')
            if qualified and m.group() == ns and code.startswith('::', m.end()):
                return f'<span class="fn" data-prefix>{ns}</span>'
            v=m.group(); c='comment' if v.startswith(('//','/*')) else 'str' if v.startswith(('"',"'")) else 'preproc' if v.lstrip().startswith('#') else 'num' if v[0].isdigit() or v[0]=='.' else 'kw' if v in kinds else 'fn' if v in names or v in cpp_names else ''
            return f'<span class="{c}">{esc(v)}</span>' if c else esc(v)
        parts=[]; last=0
        for m in TOKEN.finditer(code): parts.extend((esc(code[last:m.start()]),repl(m)));last=m.end()
        parts.append(esc(code[last:]));return ''.join(parts)
    def block(code, qualified=None): return '<pre class="code"><code>'+highlight(code, qualified)+'</code></pre>'
    def output_block(value, lang):
        if not value:
            return paragraph(choose(lang, 'No output on stdout.', 'Δεν γράφεται κείμενο στην τυπική έξοδο.'))
        return '<pre class="output">'+esc(value)+'</pre>'
    def pair(code,c_code,lang,level=3):
        tag = 'h'+str(level)
        return ((f'<{tag}>Ελληνικά-C</{tag}>'+block(code)) if code else '')+((f'<{tag}>C</{tag}>'+block(c_code)) if c_code else '')
    def catname(key,lang):return CAT_EN[key] if lang=='en' else cats.get(key,EXTRA_EL.get(key,key))
    def url(frompath,to): return posixpath.relpath(to,posixpath.dirname(frompath) or '.')
    def link(frompath,to,label,active=False):return f'<a href="{esc(url(frompath,to))}"'+(' aria-current="page"' if active else '')+'>'+esc(label)+'</a>'
    def section(sid,title,body):return f'<section id="{sid}"><h2>{esc(title)}</h2>{body}</section>'
    def params_for(e,lang):
        out=[]
        for key,text in e.get('params',[]):
            parts=list(re.finditer(r'(?<!\w)(EN|EL):\s*',text))
            values={m.group(1).lower():text[m.end():parts[i+1].start() if i+1<len(parts) else len(text)].strip(' ;\n') for i,m in enumerate(parts)}
            if not parts: values['el' if re.search(r'[\u0370-\u03ff]',text) else 'en']=text
            out.append((key,values.get(lang,'')))
        return out
    def gaps(e,lang):
        # Metrics are intentionally conservative: content presence is not expert verification.
        call=e.get('callable_macro') or e['kind'] in ('function-alias','function-macro','function-or-macro-alias')
        missing=[]
        if call:
            if not e.get('c_declaration'):missing.append('declaration')
            if not re.search(r'\(\s*(?:void)?\s*\)', e.get('c_declaration','')) and (not e.get('params') or not all(v for _,v in params_for(e,lang))):missing.append('parameters')
            if not e.get('returns_'+lang):missing.append('returns')
            if not any(x.get('code') and x.get('c_code') and x.get('why_'+lang) for x in e.get('examples',[])):missing.append('examples')
        if not e.get('notes_'+lang):missing.append('notes')
        if not e.get('history_'+lang):missing.append('history')
        return missing
    gap_names={'declaration':('declaration','δήλωση'),'parameters':('parameters','παράμετροι'),'returns':('return values','τιμές επιστροφής'),'examples':('paired examples and explanation','ζεύγη παραδειγμάτων και επεξήγηση'),'notes':('detailed notes','αναλυτικές σημειώσεις'),'history':('history','ιστορικό')}
    def shell(lang, path, title, body, crumb=(), side=(), prevnext=(), target='', *, at_root=False):
        t = lambda en, el: choose(lang, en, el)
        base = path if at_root else lang+'/'+path
        other = 'el' if lang == 'en' else 'en'
        alternate = url(base, other+'/'+path)
        def L(p, label, active=False):
            return link(base, lang+'/'+p, label, active)
        globalnav = [
            ('index.html', t('Manual', 'Εγχειρίδιο')),
            ('language.html', t('Language', 'Γλώσσα')),
            ('library.html', t('Library', 'Βιβλιοθήκη')),
            ('learn.html', t('Learn C', 'Μαθήματα C')),
            ('cpp.html', 'C++'),
            ('standards.html', t('Standards', 'Πρότυπα')),
            ('tools.html', t('Tools', 'Εργαλεία'))]
        active = crumb[0][0] if crumb else path
        nav = ''.join(L(p, n, p == active) for p, n in globalnav)
        crumbs = ' <span aria-hidden="true">›</span> '.join(
            [L('index.html', t('Manual', 'Εγχειρίδιο'))]+[L(p,n) for p,n in crumb])
        siblings = ''.join(L(p, n) for p,n in prevnext)
        # Reuse the article headings for the desktop and narrow-screen outlines.
        headings = re.findall(r'<section id="([^"]+)"><h2>([^<]+)</h2>', body)
        outline = ''.join(f'<li><a href="#{sid}">{label}</a></li>' for sid,label in headings)
        onpage = t('On this page', 'Στη σελίδα')
        field = 'manual-query' if path == 'search.html' else 'q'
        mobile = sidebar = ''
        if len(headings) > 1:
            mobile = f'<details class="jump"><summary>{onpage}</summary><ul>{outline}</ul></details>'
            sidebar = f'<h2>{onpage}</h2><ul>{outline}</ul>'
        for label, items in side:
            links = ''.join('<li>'+L(p,n,p==path)+'</li>' for p,n in items)
            sidebar += f'<h2>{esc(label)}</h2><ul>{links}</ul>'
        switch = ''.join(
            f'<strong lang="{key}" aria-current="true">{label}</strong>' if key == lang else
            f'<a id="language-switch" hreflang="{key}" lang="{key}" href="{alternate}">{label}</a>'
            for key,label in [('en','English'),('el','Ελληνικά')])
        community = ''.join(f'<script src="{url(base,script)}"></script>'
                            for script in ('community-data.js','manual-community.js')) if target else ''
        search = t('Search the manual', 'Αναζήτηση στο εγχειρίδιο')
        return f'''<!doctype html>
<html lang="{lang}" data-theme="system"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="light dark"><title>{esc(title)} — Ελληνικά-C</title>
<link rel="alternate" hreflang="{other}" href="{alternate}">
<link rel="stylesheet" href="{url(base,'manual.css')}"><script src="{url(base,'manual-theme.js')}"></script>
</head><body data-doc-target="{esc(target)}">
<a class="skip" href="#content">{t('Skip to content','Μετάβαση στο περιεχόμενο')}</a>
<header class="bar"><div class="bar-inner">
{L('index.html','Ελληνικά-C')}
<form role="search" action="{url(base,lang+'/search.html')}">
<label class="sr" for="{field}">{search}</label><input id="{field}" name="q" type="search" placeholder="{search}">
<button>{t('Search','Αναζήτηση')}</button></form>
<nav class="languages" aria-label="{t('Language','Γλώσσα')}">{switch}</nav>
<label class="theme"><span class="sr">{t('Theme','Θέμα')}</span><select id="theme-select">
<option value="system">{t('System','Σύστημα')}</option><option value="light">{t('Light','Φωτεινό')}</option><option value="dark">{t('Dark','Σκοτεινό')}</option>
</select></label></div>
<nav class="chapters" aria-label="{t('Manual navigation','Πλοήγηση εγχειριδίου')}">{nav}</nav></header>
<div class="breadcrumbs"><nav aria-label="{t('Breadcrumbs','Διαδρομή')}">{crumbs}</nav>
<nav aria-label="{t('Adjacent entries','Γειτονικά λήμματα')}">{siblings}</nav></div>
<div class="layout"><main id="content"><h1>{esc(title)}</h1>{mobile}{body}</main>
<aside aria-label="{t('Contents and navigation','Περιεχόμενα και πλοήγηση')}">{sidebar}</aside></div>
<footer>Ελληνικά-C {esc(data['project']['version'])} · {L('sources.html',t('References','Πηγές'))}</footer>
<script src="{url(base,'theme.js')}"></script><script src="{url(base,'manual-navigation.js')}"></script>{community}
</body></html>'''
    def write(lang,path,title,body,**kw):
        p=site/lang/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(shell(lang,path,title,body,**kw),encoding='utf-8')
    def entry_list(lang,path,es):
        label = choose(lang, 'Short form', 'Σύντομη γραφή')
        items = []
        for e in es:
            symbol = link(lang+'/'+path,lang+'/reference/'+slug(e),e['c'])
            long_name = '<code class="alias">'+esc(e['greek'])+'</code>'
            short = ('<span class="short-form">'+label+' <code>'+esc(e['short'])+'</code></span>'
                     if e.get('short') else '')
            items.append('<li>'+symbol+long_name+short+
                         '<div class="definition">'+inline(e['summary_'+lang])+'</div></li>')
        return '<ul class="index-list">'+''.join(items)+'</ul>'
    # The catalog assigns each symbol a single primary topic. The Types index
    # also collects examples from the language and standard header chapters.
    builtins = 'int char short long signed unsigned float double _Bool void _Complex _Imaginary _BitInt _Decimal32 _Decimal64 _Decimal128'.split()
    declarations = 'pointer array enum struct union typedef const volatile restrict _Atomic typeof typeof_unqual'.split()
    type_sections = [
        ('contents', ('Built-in types', 'Ενσωματωμένοι τύποι'), [names[c] for c in builtins]),
        ('declarations', ('Declarations and derived types','Δηλώσεις και παράγωγοι τύποι'),
         [names[c] for c in declarations])]
    for header, group in sorted(headers.items()):
        selected = [e for e in group if e['kind'] in ('type-alias','typedef-alias','tag-alias')]
        if selected:
            title = '<'+header+'>'
            type_sections.append(('types-'+header[:-2],(title,title),selected))
    type_count = sum(len(items) for _,_,items in type_sections)
    def type_index(lang,path):
        t = lambda en,el:choose(lang,en,el)
        text = paragraph(t('Select a name to open its example in Ελληνικά-C and C. Expand the short form to compare spellings.',
                           'Επίλεξε ένα όνομα για να δεις το παράδειγμα σε Ελληνικά-C και C. Άνοιξε τη σύντομη γραφή για να συγκρίνεις τις δύο μορφές.'))
        text += link(lang+'/'+path,lang+'/learn.html#type-names',t('How to read type names and limits','Πώς διαβάζονται οι τύποι και τα όρια'))
        for sid,labels,items in type_sections:
            rows = []
            for entry in items:
                dest = lang+'/reference/'+slug(entry)+'#examples'
                alias = entry.get('short') or entry['greek']
                rows.append('<li>'+link(lang+'/'+path,dest,entry['c'])+
                            ' <code>'+esc(alias)+'</code></li>')
            text += section(sid,t(*labels),'<ul class="topics type-links">'+''.join(rows)+'</ul>')
        return text
    report={}
    for lang in LANGS:
        t=lambda en,el:choose(lang,en,el)
        counts=Counter(g for e in entries for g in gaps(e,lang))
        report[lang]={'entries':len(entries),'fields_missing':{key:counts[key] for key in gap_names},'entries_with_no_presence_gaps':sum(not gaps(e,lang) for e in entries)}
        nav_side=[(t('Manual','Εγχειρίδιο'),[(p,n) for p,n in [('language.html',t('Language reference','Αναφορά γλώσσας')),('library.html',t('Standard library','Τυπική βιβλιοθήκη')),('learn.html',t('Learn C','Μαθήματα C')),('cpp.html','C++'),('numbers.html',t('Numbers','Αριθμοί')),('standards.html',t('C standards','Πρότυπα C')),('tools.html',t('Tooling','Εργαλεία')),('coverage.html',t('Documentation coverage','Κάλυψη τεκμηρίωσης'))]])]
        def L(path,to,label):return link(lang+'/'+path,lang+'/'+to,label)
        def listcats(path,keys):return '<ul class="topics">'+''.join('<li>'+L(path,catfile(k),catname(k,lang))+f' <small>({type_count if k=="types" else len(groups[k])})</small></li>' for k in keys)+'</ul>'
        core=[k for k in groups if not k.startswith('library/')]; lib=[k for k in groups if k.startswith('library/')]
        core.sort();lib.sort()
        write(lang,'index.html',t('Ελληνικά-C Manual','Εγχειρίδιο Ελληνικά-C'),paragraph(t('Write C with Greek names. The preprocessor expands full and short names to the same C symbol. Search for any of the three spellings.', 'Γράψε C με ελληνικά ονόματα. Ο προεπεξεργαστής αντιστοιχίζει την πλήρη και τη σύντομη γραφή στο ίδιο σύμβολο της C. Η αναζήτηση δέχεται και τις τρεις γραφές.'))+section('start',t('Getting started','Πρώτα βήματα'),'<ul>'+''.join('<li>'+L('index.html',p,n)+'</li>' for p,n in [('tools.html',t('Install and use on Linux','Εγκατάσταση και χρήση σε Linux')),('learn.html#first',t('Write your first program','Γράψε το πρώτο σου πρόγραμμα')),('learn.html#type-names',t('Choose a type and check its limits','Επιλογή τύπου και έλεγχος ορίων')),('learn.html#short-forms',t('Compare full and short names','Σύγκρινε πλήρεις και σύντομες γραφές')),('standards.html',t('C editions and portability','Εκδόσεις C και φορητότητα'))])+'</ul>')+section('lang',t('Language reference','Αναφορά γλώσσας'),listcats('index.html',core))+section('lib',t('Standard library','Τυπική βιβλιοθήκη'),paragraph(t('Browse by topic or by standard header.','Περιήγηση ανά θεματική ή τυπική κεφαλίδα.'))+L('index.html','library.html',t('All headers and topics','Όλες οι κεφαλίδες και θεματικές'))+listcats('index.html',lib))+section('coverage',t('Documentation status','Κατάσταση τεκμηρίωσης'),paragraph(t('Every catalog entry has a page in both languages. Detailed reference content is still under review; missing fields are explicitly tracked.','Κάθε λήμμα διαθέτει σελίδα και στις δύο γλώσσες. Η αναλυτική τεκμηρίωση βρίσκεται υπό έλεγχο· τα ελλιπή πεδία καταγράφονται ρητά.'))+L('index.html','coverage.html',t('View coverage report','Δείτε την αναφορά κάλυψης'))),side=nav_side)
        write(lang, 'numbers.html', t('Numeric literals', 'Αριθμητικές σταθερές'),
              number_guide(data, lang, t, section, paragraph, block, output_block), side=nav_side)
        write(lang, 'cpp.html', t('Getting started with C++', 'Πρώτα βήματα στη C++'),
              cpp_guide(data, lang, t, section, paragraph, block, output_block, TOKEN), side=nav_side)
        write_reference(data, lang, t, write, section, paragraph, block, output_block, TOKEN)
        write(lang,'language.html',t('Language reference','Αναφορά γλώσσας'),listcats('language.html',core),side=nav_side)
        hdrs=sorted(set(headers)|set(guides))
        write(lang,'library.html',t('Standard library reference','Αναφορά τυπικής βιβλιοθήκης'),section('topics',t('Topics','Θεματικές'),listcats('library.html',lib))+section('headers',t('Standard headers','Τυπικές κεφαλίδες'),'<ul class="index-list">'+''.join('<li>'+L('library.html',headerfile(h),'<'+h+'>')+'<div class="definition">'+inline(guides.get(h,{}).get(lang,''))+'</div>'+'</li>' for h in hdrs)+'</ul>'),side=nav_side)
        for k,es in groups.items():
            path=catfile(k); parent='library.html' if k.startswith('library/') else 'language.html'; parentname=t('Standard library','Τυπική βιβλιοθήκη') if parent=='library.html' else t('Language','Γλώσσα')
            content = (type_index(lang,path) if k == 'types' else
                       section('contents',t('Table of contents','Πίνακας περιεχομένων'),entry_list(lang,path,es)))
            if k == 'expressions':
                topics = [('updates',t('Increment and decrement','Αύξηση και μείωση')),
                          ('remainder',t('Division and remainder','Διαίρεση και υπόλοιπο')),
                          ('division',t('Type conversions','Μετατροπές τύπων')),
                          ('flow',t('Comparisons and assignment','Συγκρίσεις και ανάθεση')),
                          ('pointers',t('Addresses and pointers','Διευθύνσεις και δείκτες'))]
                content = section('lessons',t('Worked examples','Λυμένα παραδείγματα'),
                    '<ul>'+''.join('<li>'+L(path,'learn.html#'+sid,label)+'</li>' for sid,label in topics)+'</ul>') + content
            write(lang,path,catname(k,lang),content,crumb=[(parent,parentname)],side=[(parentname,[(catfile(x),catname(x,lang)) for x in (lib if parent=='library.html' else core)])])
        for h in hdrs:
            g=guides.get(h,{}); path=headerfile(h); body=paragraph(g.get(lang,''))+section('include',t('Usage','Χρήση'),block('#include <ellinika-c/ελληνικά.h>\n#include <'+h+'>'))
            if g.get('history_'+lang):body+=section('history',t('History and notes','Ιστορικό και σημειώσεις'),paragraph(g['history_'+lang]))
            if g.get('source_c'):body+=section('examples',t('Examples','Παραδείγματα'),paragraph(g.get('label_'+lang,''))+pair(g.get('source_el',''),g['source_c'],lang))
            if g.get('lesson_symbols'):
                lesson=paragraph(g['lesson_'+lang])+entry_list(lang,path,[ids[key] for key in g['lesson_symbols']])
                body+=section('practice',t('Try it step by step','Δοκίμασε βήμα προς βήμα'),lesson)
            if 'expected' in g or 'sample_output' in g:
                heading = (t('Expected output','Αναμενόμενη έξοδος') if 'expected' in g
                           else t('Sample output on Linux x86-64','Ενδεικτική έξοδος σε Linux x86-64'))
                output = g.get('expected',g.get('sample_output'))
                body+=section('output',heading,output_block(output,lang))
            if h == 'inttypes.h':
                formats = paragraph(t(
                    'Read `διάβ_16_γ32` in three parts. The prefix `διάβ` selects input (`SCN`), `16` selects hexadecimal, and `γ32` matches `FAST32`. For output (`PRI`), change the prefix to `εμφ`. The table links to complete examples.',
                    'Διάβασε το `διάβ_16_γ32` σε τρία μέρη. Το `διάβ` δηλώνει ανάγνωση (`SCN`), το `16` δεκαεξαδική μορφή και το `γ32` αντιστοιχεί στο `FAST32`. Για εκτύπωση (`PRI`) βάλε `εμφ` στην αρχή. Ο πίνακας οδηγεί σε πλήρη παραδείγματα.'))
                formats += paragraph(t(
                    'Choose `10` for signed decimal, `10α` for unsigned decimal, `8` for octal and `2` for binary (C23). With `ακ`, input uses the prefix of the number to find its base and output is signed decimal. A final `κ` in `16κ` or `2κ` requests uppercase output. Uppercase binary is optional.',
                    'Χρησιμοποίησε `10` για προσημασμένο δεκαδικό, `10α` για απρόσημο δεκαδικό, `8` για οκταδικό και `2` για δυαδικό (C23). Με το `ακ` η ανάγνωση αναγνωρίζει τη βάση από το πρόθεμα του αριθμού και η εκτύπωση δίνει προσημασμένο δεκαδικό. Το `κ` στα `16κ` και `2κ` ζητά κεφαλαία στην εκτύπωση. Η δυαδική μορφή με κεφαλαία είναι προαιρετική.'))
                formats += paragraph(t(
                    'The last part follows the type. Use `32` for exactly 32 bits, `τ32` for `LEAST32`, or `γ32` for `FAST32`. The latter two have at least 32 bits. The same pattern works with 8, 16 and 64. Use `μεγ` for `MAX` and `δ` for `PTR`.',
                    'Το τελευταίο μέρος ακολουθεί τον τύπο. Γράψε `32` για ακριβώς 32 μπιτ, `τ32` για `LEAST32` ή `γ32` για `FAST32`. Οι δύο τελευταίοι τύποι έχουν τουλάχιστον 32 μπιτ. Το ίδιο ισχύει για 8, 16 και 64. Γράψε `μεγ` για `MAX` και `δ` για `PTR`.'))
                rows = []
                for sym, text, result in [('SCNxFAST32','2a','42'),('SCNiLEAST16','0x2a','42'),
                                          ('PRIuFAST32','42','42'),('PRIxFAST32','42','2a'),
                                          ('PRIXFAST32','42','2A'),('PRIbMAX','42','0b101010')]:
                    item = names[sym]
                    dest = 'reference/'+slug(item)+'#examples'
                    rows.append('<tr><td>'+L(path,dest,sym)+'</td><td><code>'+esc(item['short'])+
                                '</code></td><td><code>'+text+' → '+result+'</code></td></tr>')
                formats += ('<table><thead><tr><th scope="col">C</th><th scope="col">Ελληνικά-C</th>'
                            '<th scope="col">'+t('Example','Παράδειγμα')+'</th></tr></thead><tbody>'+
                            ''.join(rows)+'</tbody></table>')
                body+=section('formats',t('Reading integer format names','Οι σύντομες γραφές των μορφών ακεραίων'),formats)
            body+=section('contents',t('Table of contents','Πίνακας περιεχομένων'),entry_list(lang,path,headers[h]))
            write(lang,path,'<'+h+'>',body,crumb=[('library.html',t('Standard library','Τυπική βιβλιοθήκη'))],side=[(t('Standard headers','Τυπικές κεφαλίδες'),[(headerfile(x),'<'+x+'>') for x in hdrs])])
        for e in entries:
            path='reference/'+slug(e)
            h=e.get('header')
            group=headers[h] if h else groups[e['category']]
            ix=group.index(e)
            def add(sid,label,content):
                nonlocal body
                if content:
                    body += section(sid,label,content)
            meta = [esc(t(*KINDS[e['kind']])), esc(e['standard'])]
            if h:
                meta.append(L(path,headerfile(h),'<'+h+'>'))
            body = '<p class="meta">'+' · '.join(meta)+'</p>'
            label = t('Full name','Πλήρης γραφή') if e.get('aliasable',True) else t('Greek term','Ελληνικός όρος')
            body += '<div class="spellings"><span>'+label+' <code class="alias">'+esc(e['greek'])+'</code></span>'
            if e.get('short'):
                body += '<span class="short-form">'+t('Short form','Σύντομη γραφή')+' <code>'+esc(e['short'])+'</code></span>'
            body += '</div>'
            if e.get('examples') and not e.get('c_declaration'):
                body += '<a class="example-link" href="#examples">'+t('Jump to examples','Μετάβαση στα παραδείγματα')+'</a>'
            if e['c'] in counterparts:
                other = counterparts[e['c']][1]
                label = t('C++ spelling', 'Γραφή στη C++')
                body += '<p>'+label+' · '+L(path, member_path(other), other['c'])
                body += ' · <code class="alias">'+esc(data['cpp']['namespace']['short']+'::'+other['short'])+'</code></p>'
                if e['c'] == 'remove':
                    body += paragraph(t('Use #include <cstdio> for the file operation. The algorithm with the same name works on a sequence.',
                                        'Για αρχεία χρησιμοποίησε την κεφαλίδα <cstdio>. Ο ομώνυμος αλγόριθμος επεξεργάζεται ακολουθίες.'))
            description = paragraph(e['summary_'+lang])
            if not e.get('aliasable',True):
                description += paragraph(t('The Greek term is for reference only. Use C syntax in your program.',
                                           'Ο ελληνικός όρος είναι επεξηγηματικός. Στο πρόγραμμα χρησιμοποίησε τη σύνταξη της C.'))
            compact = e.get('examples') and e.get('syntax') == e['greek'] and not e.get('c_declaration')
            if e.get('syntax') and not compact:
                description += '<h3>Ελληνικά-C</h3>'+block(e['syntax'])
            if e.get('short') and not compact:
                short_sig = re.sub(r'\b'+re.escape(e['greek'])+r'\b', e['short'], e.get('syntax') or e['greek'])
                description += '<h3>'+t('Short form','Σύντομη γραφή')+'</h3>'+block(short_sig)
            if e.get('c_declaration'):
                description += '<h3>'+t('C synopsis','Σύνοψη C')+'</h3>'+block(e['c_declaration'])
            if e.get('aliasable',True) and not compact:
                description += paragraph(t('Both spellings expand to ' if e.get('short') else 'The Greek name expands to ',
                                           'Και οι δύο γραφές αντιστοιχούν στο ' if e.get('short') else 'Η ελληνική γραφή αντιστοιχεί στο ')+
                                         '`'+e['c']+'`'+'.')
            if e.get('legacy_greek'):
                label = (t('Compatibility spelling', 'Παλαιότερη γραφή για συμβατότητα')
                         if e.get('aliasable',True) else t('Previous term','Παλαιότερος όρος'))
                description += ('<details class="variant legacy"><summary>'+label+
                                '</summary><p><code>'+esc(e['legacy_greek'])+'</code></p></details>')
            if e.get('c_aliases'):description+=paragraph(t('Other C spellings: ','Άλλες γραφές στη C: ')+', '.join(e['c_aliases']))
            add('description',t('Description','Περιγραφή'),description)
            ps=params_for(e,lang)
            if ps:add('parameters',t('Parameters','Παράμετροι'),'<dl>'+''.join('<dt><code>'+esc(k)+'</code></dt><dd>'+paragraph(v or t('Translation pending.','Εκκρεμεί μετάφραση.'))+'</dd>' for k,v in ps)+'</dl>')
            add('returns',t('Return values','Τιμές επιστροφής'),paragraph(e.get('returns_'+lang)))
            add('warnings',t('Errors and warnings','Σφάλματα και προειδοποιήσεις'),'<div class="warning">'+paragraph(e['warning_'+lang])+'</div>' if e.get('warning_'+lang) else '')
            add('changelog',t('Standard and history','Πρότυπο και ιστορικό'),'<table><thead><tr><th scope="col">'+t('Edition','Έκδοση')+'</th><th scope="col">'+t('Details','Λεπτομέρειες')+'</th></tr></thead><tbody><tr><td>'+esc(e['standard'])+'</td><td>'+inline(e.get('history_'+lang) or t('Catalog classification; detailed history pending.','Ταξινόμηση καταλόγου· εκκρεμεί αναλυτικό ιστορικό.'))+'</td></tr></tbody></table>')
            exs=e.get('examples') or ([{'code':e['example']}] if e.get('example') else [])
            if exs:
                examples=[]
                for n,x in enumerate(exs,1):
                    title=t('Example #','Παράδειγμα #')+str(n); desc=x.get('title_'+lang)
                    if desc:title+=' — '+desc
                    if x.get('standard'):title+=' · '+x['standard'].upper()
                    ex='<article class="example"><h3>'+inline(title)+'</h3>'+pair(x.get('code',''),x.get('c_code',''),lang,4)
                    if e.get('short') and x.get('c_code'):
                        short_code = abbreviated(x['code'], e['greek'], e['short'])
                        label = t('Use the short form', 'Με τη σύντομη γραφή')
                        ex += ('<details class="variant"><summary>'+label+' <code>'+
                               esc(e['short'])+'</code></summary>'+block(short_code)+'</details>')
                    if not x.get('c_code'):ex+=paragraph(t('Fragment, not a standalone program.','Απόσπασμα, όχι αυτοτελές πρόγραμμα.'))
                    if x.get('stdin'):
                        ex+='<h4>'+t('Standard input','Τυπική είσοδος')+'</h4><pre class="output">'+esc(x['stdin'])+'</pre>'
                    if x.get('expected_verified') or x.get('expected'):
                        ex+='<h4>'+t('Expected output','Αναμενόμενη έξοδος')+'</h4>'+output_block(x.get('expected'),lang)
                    if x.get('alternate_stdout'):
                        ex+='<h4>'+t('Other valid output','Άλλη έγκυρη έξοδος')+'</h4><pre class="output">'+esc(''.join(x['alternate_stdout']))+'</pre>'
                    if x.get('expected_scope'):ex+=paragraph(x.get('expected_scope_'+lang) or x['expected_scope'])
                    if x.get('expected_stderr'):ex+='<h4>'+t('Standard error','Τυπική έξοδος σφαλμάτων')+' (stderr)</h4><pre class="output">'+esc(x['expected_stderr'])+'</pre>'
                    ex+=paragraph(x.get('why_'+lang))+'</article>';examples.append(ex)
                command = f"ellinika-c show '{e['c']}' --example"
                extract = paragraph(t(f'Run `{command}` to print the first Greek example. Use `--example=en` for conventional C.',
                                      f'Η εντολή `{command}` εμφανίζει το πρώτο ελληνικό παράδειγμα. Για συμβατική C βάλε `--example=en`.'))
                add('examples',t('Examples','Παραδείγματα'),extract+''.join(examples))
            if not any(all(x.get('why_'+l) == e.get('notes_'+l) for l in LANGS) for x in exs):
                add('notes',t('Notes','Σημειώσεις'),paragraph(e.get('notes_'+lang)))
            add('portability',t('Portability','Φορητότητα'),paragraph(e.get('portability_'+lang)))
            add('practice',t('Practice','Εξάσκηση'),paragraph(e.get('exercises_'+lang)))
            if (e['id'] in ('decimal32','decimal64','decimal128') or
                    any('δ64(' in x['code'] or 'δ128(' in x['code'] for x in exs)):
                add('literals', t('Decimal notation','Δεκαδική γραφή'),
                    '<p>'+L(path, 'numbers.html#decimal', t('Read DF, DD and DL in Greek',
                    'Πώς γράφονται στα ελληνικά οι καταλήξεις DF, DD και DL'))+'</p>')
            if h == 'inttypes.h' and e['c'].startswith(('SCN','PRI')):
                add('formats',t('Short form guide','Οδηγός σύντομων γραφών'),
                    '<p>'+L(path,'headers/inttypes.html#formats',
                        t('How to choose the conversion and integer width','Πώς να επιλέξεις μετατροπή και πλάτος ακεραίου'))+'</p>')
            if e['id'] == 'concept-pointer':
                add('lesson', t('Pointer lessons','Μαθήματα για δείκτες'),
                    '<p>'+L(path,'learn.html#pointers',t('Follow a pointer step by step','Ακολούθησε έναν δείκτη βήμα προς βήμα'))+
                    ' · '+L(path,'learn.html#functions',t('Pass an address to a function','Πέρασε μια διεύθυνση σε συνάρτηση'))+'</p>')
            related=[]
            for k in e.get('related',[]):
                r=ids.get(k) or names.get(k)
                if r:related.append(r)
            if related:add('see-also',t('See also','Δείτε επίσης'),entry_list(lang,path,related))
            add('references',t('References','Πηγές'),paragraph(t('Consult the applicable ISO/IEC 9899 edition and the implementation documentation for normative behavior.','Για την κανονιστική συμπεριφορά συμβουλευτείτε την αντίστοιχη έκδοση ISO/IEC 9899 και την τεκμηρίωση της υλοποίησης.'))+L(path,'sources.html',t('Project source register','Κατάλογος πηγών')))
            missing=gaps(e,lang)
            if missing:add('coverage',t('Documentation status','Κατάσταση τεκμηρίωσης'),'<p class="pending">'+t('Further authoring or applicability review needed: ','Απαιτείται συμπλήρωση ή έλεγχος εφαρμογής: ')+esc(', '.join(t(*gap_names[x]) for x in missing))+'</p>')
            add('community',t('Community and local notes','Κοινότητα και τοπικές σημειώσεις'),'<div id="community-notes"><p>'+t('No external notes loaded for this entry.','Δεν έχουν φορτωθεί εξωτερικές σημειώσεις για το λήμμα.')+'</p></div>')
            prevnext=[]
            if ix:prevnext.append(('reference/'+slug(group[ix-1]),'‹ '+group[ix-1]['c']))
            if ix+1<len(group):prevnext.append(('reference/'+slug(group[ix+1]),group[ix+1]['c']+' ›'))
            parent=headerfile(h) if h else catfile(e['category']); parentname='<'+h+'>' if h else catname(e['category'],lang)
            parentroot='library.html' if h or e['category'].startswith('library/') else 'language.html'
            nearby = [(parent,t('All entries','Όλα τα λήμματα'))]
            nearby += [('reference/'+slug(s),s['c']) for s in group[max(0,ix-8):ix+9]]
            rootname = t('Standard library','Τυπική βιβλιοθήκη') if parentroot=='library.html' else t('Language','Γλώσσα')
            write(lang,path,e['c'],body,crumb=[(parentroot,rootname),(parent,parentname)],
                  side=[(parentname,nearby)],prevnext=prevnext,target=e['c'])
        title, sourcebody = source_register(lang)
        write(lang, 'sources.html', title, sourcebody, side=nav_side)
        if lang == 'en':
            # Keep the current source register available at its bookmarked root URL.
            root_page = shell(lang, 'sources.html', title, sourcebody, side=nav_side, at_root=True)
            (site/'sources.html').write_text(root_page, encoding='utf-8')
        fields=report[lang]['fields_missing']; body=paragraph(t('Counts are field-presence indicators, not a certification of correctness. A missing field may be inapplicable and still needs review.','Οι μετρήσεις αφορούν την παρουσία πεδίων, όχι πιστοποίηση ορθότητας. Ένα ελλιπές πεδίο μπορεί να μην εφαρμόζεται και χρειάζεται έλεγχο.'))+'<table class="coverage"><thead><tr><th scope="col">'+t('Field','Πεδίο')+'</th><th scope="col">'+t('Entries needing review','Λήμματα προς έλεγχο')+'</th></tr></thead><tbody>'+''.join('<tr><td>'+esc(t(*gap_names[k]))+'</td><td>'+str(v)+'</td></tr>' for k,v in sorted(fields.items()))+'</tbody></table>'
        from cpp_coverage import audit
        cxx = audit(data)
        cpp_count, cpp_alias_count, cpp_method_count = cxx['guides'], cxx['library_names'], cxx['methods']
        body += section('cpp-coverage','C++23',paragraph(t(
            f'The {cpp_count} header guides cover {cpp_alias_count} library names. The optional member header adds {cpp_method_count} method names. Each header can contain more declarations and overloads than the guide shows.',
            f'Οι {cpp_count} οδηγοί κεφαλίδων καλύπτουν {cpp_alias_count} ονόματα βιβλιοθήκης. Η προαιρετική κεφαλίδα μεθόδων προσθέτει {cpp_method_count} ονόματα. Κάθε κεφαλίδα μπορεί να περιέχει περισσότερες δηλώσεις και υπερφορτώσεις από όσες παρουσιάζει ο οδηγός.')) +
            '<p><a href="cpp-headers.html">'+t('Header inventory','Κατάλογος κεφαλίδων')+'</a> · <a href="cpp-members.html">'+t('Member calls','Κλήσεις μεθόδων')+'</a> · <a href="cpp.html#reserved">register</a></p>')
        checks = ''.join(
            f'<tr><th scope="row"><a href="cpp-headers/{h}.html">&lt;{h}&gt;</a></th>'
            f'<td>{report["mapped"]} / {report["total"]}</td></tr>'
            for h,report in cxx['name_inventories'].items())
        body += section('inventories',t('Selected C++ name checks','Έλεγχος επιλεγμένων ονομάτων C++'),
            paragraph(t(
                'These checks compare spellings with separate lists from draft N4950. They count algorithms and numeric operations, bit operations and endian, mathematical constants and templates, integer types for standard widths, type traits and named declarations in C compatibility headers. A name can appear in more than one header. Overloads and macros are outside these counts. Use `features --std c++23` to check your installation.',
                'Οι έλεγχοι συγκρίνουν τις γραφές με ξεχωριστούς καταλόγους του σχεδίου N4950. Μετρούν αλγορίθμους και αριθμητικές πράξεις, πράξεις σε μπιτ και τη διάταξη byte, μαθηματικές σταθερές και πρότυπα, ακέραιους τύπους για τα τυπικά πλάτη, ιδιότητες και μετασχηματισμούς τύπων και ονόματα στις κεφαλίδες συμβατότητας με τη C. Ένα όνομα μπορεί να ανήκει σε πολλές κεφαλίδες. Δεν μετρούνται υπερφορτώσεις και μακροεντολές. Έλεγξε την εγκατάστασή σου με `features --std c++23`.')) +
            '<table><thead><tr><th scope="col">'+t('Header','Κεφαλίδα')+'</th><th scope="col">'+
            t('Mapped / listed','Με αντιστοίχιση / σύνολο')+'</th></tr></thead><tbody>'+checks+'</tbody></table>')
        write(lang,'coverage.html',t('Documentation coverage','Κάλυψη τεκμηρίωσης'),body,side=nav_side)
        write(lang,'search.html',t('Search the manual','Αναζήτηση εγχειριδίου'),f'<p>{t("Search by name, header, description or lesson topic. Try ++, %, or pointers.","Αναζήτησε όνομα, κεφαλίδα, περιγραφή ή θέμα μαθήματος. Δοκίμασε ++, % ή δείκτες.")}</p><p id="search-count" role="status"></p><ul id="manual-results" class="index-list"></ul><script src="../search-index.js"></script><script src="../manual-search.js"></script><noscript><p>{t("JavaScript is required for offline search; use the indexes instead.","Η αναζήτηση εκτός σύνδεσης απαιτεί JavaScript· χρησιμοποιήστε τα ευρετήρια.")}</p></noscript>',side=nav_side)
        from manual_lessons import guides_for
        for page,title,content in guides_for(lang,block,pair,section,lambda dest,label:L("index.html",dest,label)):
            if page == 'learn.html':
                content += section('numbers',t('Numeric literals','Αριθμητικές σταθερές'),
                    '<p>'+L(page,'numbers.html',t('Write hexadecimal, octal, binary and decimal constants',
                    'Γράψε δεκαεξαδικές, οκταδικές, δυαδικές και δεκαδικές σταθερές'))+'</p>')
                rows = []
                for entry in groups['expressions']:
                    if not entry['id'].startswith('bitwise-'):
                        continue
                    dest = 'reference/'+slug(entry)+'#examples'
                    rows.append('<tr><td>'+L(page,dest,entry['c'])+'</td><td><code>'+
                                esc(entry['short'])+'</code></td><td>'+esc(entry['summary_'+lang])+'</td></tr>')
                guide = paragraph(t(
                    'A bit is a binary digit, either 0 or 1. Bitwise operators work on the matching positions of integer operands. In contrast, logical operators such as `&&` test the truth of whole values. For example, `6u & 3u` gives 2, while `6u && 3u` gives 1 because both numbers are nonzero.',
                    'Ένα μπιτ είναι ένα δυαδικό ψηφίο, 0 ή 1. Οι τελεστές κατά μπιτ συνδυάζουν ψηφία στις αντίστοιχες θέσεις των ακεραίων. Οι λογικοί τελεστές όπως το `&&` ελέγχουν ολόκληρες τιμές. Για παράδειγμα, το `6u & 3u` δίνει 2, ενώ το `6u && 3u` δίνει 1 επειδή και οι δύο αριθμοί είναι διάφοροι του μηδενός.'))
                guide += paragraph(t(
                    'Read `δυφ_αή_α` in three parts. The prefix `δυφ` means binary digit, `αή` means exclusive OR and the final `_α` means assignment. The suffix `u` on a number marks an unsigned constant.',
                    'Διάβασε το `δυφ_αή_α` σε τρία μέρη. Το `δυφ` σημαίνει δυαδικό ψηφίο, το `αή` αποκλειστικό Ή και η κατάληξη `_α` ανάθεση. Το `u` στο τέλος ενός αριθμού δηλώνει απρόσημη σταθερά.'))
                guide += block('απρόσημος ακέραιος x = 6u;\nx δυφ_αή_α 3u;')
                guide += paragraph(t(
                    'The assignment `x ^= 3u` flips the two lowest bits. In binary, `110 ^ 011` gives `101`, so `x` becomes 5. Repeat the operation to restore 6. Select a C operator below for the full program.',
                    'Η ανάθεση `x ^= 3u` αντιστρέφει τα δύο λιγότερο σημαντικά μπιτ. Στο δυαδικό σύστημα η πράξη `110 ^ 011` δίνει `101`, οπότε η `x` γίνεται 5. Επανάλαβε την πράξη για να επανέλθει το 6. Επίλεξε έναν τελεστή της C για να δεις το πλήρες πρόγραμμα.'))
                guide += ('<table class="bit-ops"><thead><tr><th scope="col">C</th><th scope="col">'+
                          t('Short form','Σύντομη γραφή')+'</th><th scope="col">'+t('Operation','Πράξη')+
                          '</th></tr></thead><tbody>'+''.join(rows)+'</tbody></table>')
                content += section('bitwise', t('Bitwise operators','Τελεστές κατά μπιτ'),guide)
            write(lang,page,title,content,side=nav_side)
    (site/'manual-coverage.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    # Keep category bookmarks from the old root index usable without JavaScript.
    bookmarks = ''.join(f'<p class="bookmark" id="{esc(k)}">'+
                        link('index.html','el/'+catfile(k),cats[k])+'</p>' for k in cats if groups[k])
    (site/'index.html').write_text(f'''<!doctype html>
<html lang="el" data-theme="system"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Ελληνικά-C · Εγχειρίδιο / Manual</title>
<link rel="stylesheet" href="manual.css"><script src="manual-theme.js"></script></head>
<body class="entrance"><main><h1>Ελληνικά-C</h1>
<div class="editions"><div lang="en"><h2><a href="en/index.html" hreflang="en">English manual</a></h2>
<p>Learn C with paired examples or look up a name in either language.</p>
<a href="en/learn.html#first">First C lesson</a><a href="en/library.html">C library</a><a href="en/cpp.html">Getting started with C++</a></div>
<div lang="el"><h2><a href="el/index.html" hreflang="el">Ελληνικό εγχειρίδιο</a></h2>
<p>Μάθε C με παράλληλα παραδείγματα ή αναζήτησε ένα όνομα σε μία από τις δύο γλώσσες.</p>
<a href="el/learn.html#first">Πρώτο μάθημα C</a><a href="el/library.html">Βιβλιοθήκη C</a><a href="el/cpp.html">Πρώτα βήματα στη C++</a></div></div>
{bookmarks}<footer>Ελληνικά-C {esc(data['project']['version'])} · <a href="el/sources.html">Πηγές</a> · <a href="en/sources.html" lang="en">References</a></footer>
</main></body></html>''',encoding='utf-8')
    for name in ('manual.css','theme.js','manual-cpp.js','manual-navigation.js','manual-theme.js','manual-search.js','manual-community.js'):
        (site/name).write_text((ROOT/'docs/manual-assets'/name).read_text(encoding='utf-8'),encoding='utf-8')
