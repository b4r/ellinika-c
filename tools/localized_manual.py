"""Generate separate, offline, PHP-manual-inspired English and Greek editions.

The canonical catalog remains the only symbol database. Missing prose is disclosed,
not replaced with a mechanically generated claim of technical completeness.
"""
from collections import defaultdict, Counter
from pathlib import Path
import html, json, posixpath, re
from manual_model import slug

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
TOKEN=re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|^[ \t]*#[^\n]*|\b(?:0[xX][0-9a-fA-F]+|[0-9]+(?:\.[0-9]+)?)\b|[^\W\d]\w*',re.M)

def generate(data,site):
    entries=data['entries']; cats=data['categories']; groups=defaultdict(list); headers=defaultdict(list)
    names={}; ids={e['id']:e for e in entries}; kinds={e['greek'] for e in entries if e['kind'] in ('keyword','conditional-keyword','operator-alias')} | {e['c'] for e in entries if e['kind'] in ('keyword','conditional-keyword')}
    for e in entries:
        names.setdefault(e['c'],e); groups[e['category']].append(e)
        if e.get('header'): headers[e['header']].append(e)
        if e.get('aliasable',True): names.setdefault(e['greek'],e)
        if e.get('short'): names[e['short']] = e
    for g in [*groups.values(),*headers.values()]:g.sort(key=lambda e:(e['c'].casefold(),e['id']))
    guides=json.loads((ROOT/'docs/header-guides.json').read_text(encoding='utf-8'))
    def highlight(code):
        def repl(m):
            v=m.group(); c='comment' if v.startswith(('//','/*')) else 'str' if v.startswith(('"',"'")) else 'preproc' if v.lstrip().startswith('#') else 'num' if v[0].isdigit() else 'kw' if v in kinds else 'fn' if v in names else ''
            return f'<span class="{c}">{esc(v)}</span>' if c else esc(v)
        parts=[]; last=0
        for m in TOKEN.finditer(code): parts.extend((esc(code[last:m.start()]),repl(m)));last=m.end()
        parts.append(esc(code[last:]));return ''.join(parts)
    def block(code): return '<pre class="code"><code>'+highlight(code)+'</code></pre>'
    def pair(code,c_code,lang):
        return (('<h3>Ελληνικά-C</h3>'+block(code)) if code else '')+(('<h3>C</h3>'+block(c_code)) if c_code else '')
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
    def shell(lang,path,title,body,crumb=(),side=(),prevnext=(),target=''):
        t=lambda en,el:choose(lang,en,el)
        base=lang+'/'+path; other=('el' if lang=='en' else 'en')+'/'+path
        def L(p,label,active=False):return link(base,lang+'/'+p,label,active)
        globalnav=[('index.html',t('Manual','Εγχειρίδιο')),('language.html',t('Language','Γλώσσα')),('library.html',t('Library','Βιβλιοθήκη')),('learn.html',t('Learn C','Μάθηση C')),('standards.html',t('Standards','Πρότυπα')),('tools.html',t('Tools','Εργαλεία'))]
        nav=' '.join(L(p,n,p==path) for p,n in globalnav)
        crumbs=' <span aria-hidden="true">›</span> '.join([L('index.html',t('Manual','Εγχειρίδιο'))]+[L(p,n) for p,n in crumb])
        siblings=' '.join(L(p,n) for p,n in prevnext)
        sidebar=''.join(f'<h2>{esc(label)}</h2><ul>'+''.join('<li>'+ (f'<a href="{esc(p)}">{esc(n)}</a>' if p.startswith('#') else L(p,n,p==path))+'</li>' for p,n in items)+'</ul>' for label,items in side)
        theme=t('Theme','Θέμα')
        return f'''<!doctype html><html lang="{lang}" data-theme="system"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="color-scheme" content="light dark"><title>{esc(title)} — Ελληνικά-C</title><link rel="alternate" hreflang="{'el' if lang=='en' else 'en'}" href="{url(base,other)}"><link rel="stylesheet" href="{url(base,'manual.css')}"><script src="{url(base,'manual-theme.js')}"></script></head><body data-doc-target="{esc(target)}"><a class="skip" href="#content">{t('Skip to content','Μετάβαση στο περιεχόμενο')}</a><header class="bar"><div class="bar-inner">{L('index.html','Ελληνικά-C')}<nav aria-label="{t('Manual navigation','Πλοήγηση εγχειριδίου')}">{nav}</nav><form action="{url(base,lang+'/search.html')}"><label class="sr" for="q">{t('Search manual','Αναζήτηση εγχειριδίου')}</label><input id="q" name="q" type="search" placeholder="{t('Search manual…','Αναζήτηση…')}"><button>{t('Search','Αναζήτηση')}</button></form></div></header><div class="breadcrumbs"><nav aria-label="{t('Breadcrumbs','Διαδρομή')}">{crumbs}</nav><nav>{siblings}</nav></div><div class="layout"><main id="content"><div class="controls"><div>{t('Language','Γλώσσα')}: <a hreflang="{'el' if lang=='en' else 'en'}" lang="{'el' if lang=='en' else 'en'}" href="{url(base,other)}">{t('Ελληνικά','English')}</a> · <strong>{t('English','Ελληνικά')}</strong></div><label>{theme} <select id="theme-select"><option value="system">{t('System','Σύστημα')}</option><option value="light">{t('Light','Φωτεινό')}</option><option value="dark">{t('Dark','Σκοτεινό')}</option></select></label></div><h1>{esc(title)}</h1>{body}</main><aside aria-label="{t('Contextual navigation','Σχετική πλοήγηση')}">{sidebar}</aside></div><footer>Ελληνικά-C {esc(data['project']['version'])} · {L('sources.html',t('References','Πηγές'))} · {link(base,'index.html',t('Legacy resources','Παλαιότεροι πόροι'))} · {t('Original documentation; ISO C semantics.','Πρωτότυπη τεκμηρίωση· σημασιολογία ISO C.')}</footer><script src="{url(base,'theme.js')}"></script>{('<script src="'+url(base,'community-data.js')+'"></script><script src="'+url(base,'manual-community.js')+'"></script>') if target else ''}</body></html>'''
    def write(lang,path,title,body,**kw):
        p=site/lang/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(shell(lang,path,title,body,**kw),encoding='utf-8')
    def entry_list(lang,path,es):
        label = choose(lang, 'Short', 'Σύντομα')
        items = []
        for e in es:
            symbol = link(lang+'/'+path,lang+'/reference/'+slug(e),e['c'])
            long_name = '<code class="alias">'+esc(e['greek'])+'</code>'
            short = ('<span class="short-form">'+label+' <code>'+esc(e['short'])+'</code></span>'
                     if e.get('short') else '')
            items.append('<li>'+symbol+long_name+short+
                         '<div class="definition">'+inline(e['summary_'+lang])+'</div></li>')
        return '<ul class="index-list">'+''.join(items)+'</ul>'
    report={}
    for lang in LANGS:
        t=lambda en,el:choose(lang,en,el)
        counts=Counter(g for e in entries for g in gaps(e,lang))
        report[lang]={'entries':len(entries),'fields_missing':{key:counts[key] for key in gap_names},'entries_with_no_presence_gaps':sum(not gaps(e,lang) for e in entries)}
        nav_side=[(t('Manual','Εγχειρίδιο'),[(p,n) for p,n in [('language.html',t('Language reference','Αναφορά γλώσσας')),('library.html',t('Standard library','Τυπική βιβλιοθήκη')),('learn.html',t('Learn C','Μάθηση C')),('standards.html',t('C standards','Πρότυπα C')),('tools.html',t('Tooling','Εργαλεία')),('coverage.html',t('Documentation coverage','Κάλυψη τεκμηρίωσης'))]])]
        def L(path,to,label):return link(lang+'/'+path,lang+'/'+to,label)
        def listcats(path,keys):return '<ul class="index-list">'+''.join('<li>'+L(path,catfile(k),catname(k,lang))+f' <small>({len(groups[k])})</small></li>' for k in keys)+'</ul>'
        core=[k for k in groups if not k.startswith('library/')]; lib=[k for k in groups if k.startswith('library/')]
        core.sort();lib.sort()
        write(lang,'index.html',t('Ελληνικά-C Manual','Εγχειρίδιο Ελληνικά-C'),paragraph(t(data['project']['description_en'],data['project']['description_el']))+section('start',t('Getting started','Πρώτα βήματα'),'<ul>'+''.join('<li>'+L('index.html',p,n)+'</li>' for p,n in [('tools.html',t('Install and use on Linux','Εγκατάσταση και χρήση σε Linux')),('learn.html',t('Learn C with paired examples','Μάθε C με ζεύγη παραδειγμάτων')),('standards.html',t('C editions and portability','Εκδόσεις C και φορητότητα'))])+'</ul>')+section('lang',t('Language reference','Αναφορά γλώσσας'),listcats('index.html',core))+section('lib',t('Standard library','Τυπική βιβλιοθήκη'),paragraph(t('Browse by topic or by standard header.','Περιήγηση ανά θεματική ή τυπική κεφαλίδα.'))+L('index.html','library.html',t('All headers and topics','Όλες οι κεφαλίδες και θεματικές'))+listcats('index.html',lib))+section('coverage',t('Documentation status','Κατάσταση τεκμηρίωσης'),paragraph(t('Every catalog entry has a page in both languages. Detailed reference content is still under review; missing fields are explicitly tracked.','Κάθε λήμμα διαθέτει σελίδα και στις δύο γλώσσες. Η αναλυτική τεκμηρίωση βρίσκεται υπό έλεγχο· τα ελλιπή πεδία καταγράφονται ρητά.'))+L('index.html','coverage.html',t('View coverage report','Δείτε την αναφορά κάλυψης'))),side=nav_side)
        write(lang,'language.html',t('Language reference','Αναφορά γλώσσας'),listcats('language.html',core),side=nav_side)
        hdrs=sorted(set(headers)|set(guides))
        write(lang,'library.html',t('Standard library reference','Αναφορά τυπικής βιβλιοθήκης'),section('topics',t('Topics','Θεματικές'),listcats('library.html',lib))+section('headers',t('Standard headers','Τυπικές κεφαλίδες'),'<ul class="index-list">'+''.join('<li>'+L('library.html',headerfile(h),'<'+h+'>')+' — '+esc(guides.get(h,{}).get(lang,''))+'</li>' for h in hdrs)+'</ul>'),side=nav_side)
        for k,es in groups.items():
            path=catfile(k); parent='library.html' if k.startswith('library/') else 'language.html'; parentname=t('Standard library','Τυπική βιβλιοθήκη') if parent=='library.html' else t('Language','Γλώσσα')
            write(lang,path,catname(k,lang),section('contents',t('Table of contents','Πίνακας περιεχομένων'),entry_list(lang,path,es)),crumb=[(parent,parentname)],side=[(parentname,[(catfile(x),catname(x,lang)) for x in (lib if parent=='library.html' else core)])])
        for h in hdrs:
            g=guides.get(h,{}); path=headerfile(h); body=paragraph(g.get(lang,''))+section('include',t('Usage','Χρήση'),block('#include <'+h+'>')+block('#include <ellinika-c/ελληνικά.h>'))
            if g.get('history_'+lang):body+=section('history',t('History and notes','Ιστορικό και σημειώσεις'),paragraph(g['history_'+lang]))
            if g.get('source_c'):body+=section('examples',t('Examples','Παραδείγματα'),paragraph(g.get('label_'+lang,''))+pair(g.get('source_el',''),g['source_c'],lang))
            if g.get('lesson_symbols'):
                lesson=paragraph(g['lesson_'+lang])+entry_list(lang,path,[ids[key] for key in g['lesson_symbols']])
                body+=section('practice',t('Try it step by step','Δοκίμασε βήμα προς βήμα'),lesson)
            if 'expected' in g or 'sample_output' in g:
                heading = (t('Expected output','Αναμενόμενη έξοδος') if 'expected' in g
                           else t('Sample output on Linux x86-64','Ενδεικτική έξοδος σε Linux x86-64'))
                output = g.get('expected',g.get('sample_output'))
                body+=section('output',heading,'<pre class="output">'+esc(output or t('(empty)','(κενή)'))+'</pre>')
            body+=section('contents',t('Table of contents','Πίνακας περιεχομένων'),entry_list(lang,path,headers[h]))
            write(lang,path,'<'+h+'>',body,crumb=[('library.html',t('Standard library','Τυπική βιβλιοθήκη'))],side=[(t('Standard headers','Τυπικές κεφαλίδες'),[(headerfile(x),'<'+x+'>') for x in hdrs])])
        for e in entries:
            path='reference/'+slug(e); sec=[]; body=''; h=e.get('header'); group=headers[h] if h else groups[e['category']]; ix=group.index(e)
            def add(sid,label,content):
                nonlocal body
                if content:sec.append(('#'+sid,label));body+=section(sid,label,content)
            call=e.get('callable_macro') or e['kind'] in ('function-alias','function-macro','function-or-macro-alias')
            description=paragraph(e['summary_'+lang])
            if h: description+=paragraph(t('Required header: ','Απαιτούμενη κεφαλίδα: '))+L(path,headerfile(h),'<'+h+'>')
            if e.get('c_declaration'):description+='<h3>'+t('C synopsis','Σύνοψη C')+'</h3>'+block(e['c_declaration'])
            if e.get('syntax'):description+='<h3>Ελληνικά-C</h3>'+block(e['syntax'])
            if e.get('aliasable',True):description+=paragraph(t('The Greek spelling is a vocabulary alias; the operation retains its C semantics.','Η ελληνική γραφή είναι λεξιλογικό ψευδώνυμο· η πράξη διατηρεί τη σημασιολογία της C.'))+block('#define '+e['greek']+' '+e['c'])
            else:description+=paragraph(t('Reference only: the Greek name is not an executable alias.','Μόνο τεκμηρίωση: το ελληνικό όνομα δεν είναι εκτελέσιμο ψευδώνυμο.'))
            if e.get('short'):
                sig = e.get('syntax') or e['greek']
                short_sig = re.sub(r'\b'+re.escape(e['greek'])+r'\b', e['short'], sig)
                description += '<h3>'+t('Short form','Σύντομη γραφή')+'</h3>'+block(short_sig)
                description += paragraph(t(
                    f"Use `{e['short']}` or `{e['greek']}` in the same file. Both expand to `{e['c']}`.",
                    f"Μπορείς να γράψεις `{e['short']}` ή `{e['greek']}` στο ίδιο αρχείο. Και οι δύο γραφές αντιστοιχούν στο `{e['c']}`."))
            if e.get('c_aliases'):description+=paragraph(t('Other C spellings: ','Άλλες γραφές στη C: ')+', '.join(e['c_aliases']))
            add('description',t('Description','Περιγραφή'),description)
            ps=params_for(e,lang)
            if ps:add('parameters',t('Parameters','Παράμετροι'),'<dl>'+''.join('<dt><code>'+esc(k)+'</code></dt><dd>'+paragraph(v or t('Translation pending.','Εκκρεμεί μετάφραση.'))+'</dd>' for k,v in ps)+'</dl>')
            add('returns',t('Return values','Τιμές επιστροφής'),paragraph(e.get('returns_'+lang)))
            add('warnings',t('Errors and warnings','Σφάλματα και προειδοποιήσεις'),'<div class="warning">'+paragraph(e['warning_'+lang])+'</div>' if e.get('warning_'+lang) else '')
            add('changelog',t('Changelog','Ιστορικό αλλαγών'),'<table><thead><tr><th>'+t('Standard profile','Προφίλ προτύπου')+'</th><th>'+t('Details','Λεπτομέρειες')+'</th></tr></thead><tbody><tr><td>'+esc(e['standard'])+'</td><td>'+inline(e.get('history_'+lang) or t('Catalog classification; detailed history pending.','Ταξινόμηση καταλόγου· εκκρεμεί αναλυτικό ιστορικό.'))+'</td></tr></tbody></table>')
            exs=e.get('examples') or ([{'code':e['example']}] if e.get('example') else [])
            if exs:
                examples=[]
                for n,x in enumerate(exs,1):
                    title=t('Example #','Παράδειγμα #')+str(n); desc=x.get('title_'+lang)
                    if desc:title+=' — '+desc
                    if x.get('standard'):title+=' · '+x['standard'].upper()
                    ex='<article class="example"><h3>'+esc(title)+'</h3>'+pair(x.get('code',''),x.get('c_code',''),lang)
                    if not x.get('c_code'):ex+=paragraph(t('Fragment, not a standalone program.','Απόσπασμα, όχι αυτοτελές πρόγραμμα.'))
                    if x.get('stdin'):
                        ex+='<h4>'+t('Standard input','Τυπική είσοδος')+'</h4><pre class="output">'+esc(x['stdin'])+'</pre>'
                    if x.get('expected_verified') or x.get('expected'):
                        ex+='<h4>'+t('Expected output','Αναμενόμενη έξοδος')+'</h4><pre class="output">'+esc(x.get('expected') or t('(empty)','(κενή)'))+'</pre>'
                    if x.get('alternate_stdout'):
                        ex+='<h4>'+t('Other valid output','Άλλη έγκυρη έξοδος')+'</h4><pre class="output">'+esc(''.join(x['alternate_stdout']))+'</pre>'
                    if x.get('expected_scope'):ex+=paragraph(x.get('expected_scope_'+lang) or x['expected_scope'])
                    if x.get('expected_stderr'):ex+='<h4>stderr</h4><pre>'+esc(x['expected_stderr'])+'</pre>'
                    ex+=paragraph(x.get('why_'+lang))+'</article>';examples.append(ex)
                add('examples',t('Examples','Παραδείγματα'),''.join(examples))
            if not any(x.get('why_'+lang) == e.get('notes_'+lang) for x in exs):
                add('notes',t('Notes','Σημειώσεις'),paragraph(e.get('notes_'+lang)))
            add('portability',t('Portability','Φορητότητα'),paragraph(e.get('portability_'+lang)))
            add('practice',t('Practice','Εξάσκηση'),paragraph(e.get('exercises_'+lang)))
            related=[]
            for k in e.get('related',[]):
                r=ids.get(k) or names.get(k)
                if r:related.append(r)
            if related:add('see-also',t('See also','Δείτε επίσης'),entry_list(lang,path,related))
            add('references',t('References','Πηγές'),paragraph(t('Consult the applicable ISO/IEC 9899 edition and the implementation documentation for normative behavior.','Για την κανονιστική συμπεριφορά συμβουλευτείτε την αντίστοιχη έκδοση ISO/IEC 9899 και την τεκμηρίωση της υλοποίησης.'))+L(path,'sources.html',t('Project source register','Κατάλογος πηγών')))
            missing=gaps(e,lang)
            if missing:add('coverage',t('Documentation status','Κατάσταση τεκμηρίωσης'),'<p class="pending">'+t('Further authoring or applicability review needed: ','Απαιτείται συμπλήρωση ή έλεγχος εφαρμογής: ')+esc(', '.join(t(*gap_names[x]) for x in missing))+'</p>')
            add('community',t('Community and local notes','Σημειώσεις κοινότητας και τοπικές σημειώσεις'),'<div id="community-notes"><p>'+t('No external notes loaded for this entry.','Δεν έχουν φορτωθεί εξωτερικές σημειώσεις για το λήμμα.')+'</p></div>')
            prevnext=[]
            if ix:prevnext.append(('reference/'+slug(group[ix-1]),'‹ '+group[ix-1]['c']))
            if ix+1<len(group):prevnext.append(('reference/'+slug(group[ix+1]),group[ix+1]['c']+' ›'))
            parent=headerfile(h) if h else catfile(e['category']); parentname='<'+h+'>' if h else catname(e['category'],lang)
            parentroot='library.html' if h or e['category'].startswith('library/') else 'language.html'
            body='<p class="subtitle"><code>'+esc(e['greek'] if lang=='en' else e['c'])+'</code> · '+esc(e['standard'])+' · '+t(*KINDS[e['kind']])+'</p>'+body
            write(lang,path,e['c'] if lang=='en' else e['greek'],body,crumb=[(parentroot,t('Standard library','Τυπική βιβλιοθήκη') if parentroot=='library.html' else t('Language','Γλώσσα')),(parent,parentname)],side=[(parentname,[(parent,t('All entries','Όλα τα λήμματα'))]+[('reference/'+slug(s),s['c'] if lang=='en' else s['greek']) for s in group[max(0,ix-8):ix+9]]),(t('On this page','Στη σελίδα'),sec)],prevnext=prevnext,target=e['c'])
        # Localized source register preserves factual attribution without copying reference prose.
        sourcebody=paragraph(t('This manual is original. The PHP manual is a structural reference; C behavior is governed by ISO/IEC 9899 and the target implementation.','Το εγχειρίδιο είναι πρωτότυπο. Το εγχειρίδιο PHP αποτελεί πρότυπο δομής· η συμπεριφορά της C καθορίζεται από ISO/IEC 9899 και την υλοποίηση.'))+'<ul><li><a href="https://www.open-std.org/jtc1/sc22/wg14/">WG14 — ISO C</a></li><li><a href="https://en.cppreference.com/w/c">cppreference — C</a></li><li><a href="https://www.php.net/manual/en/">PHP Manual</a></li></ul>'+paragraph(t('The full maintainer source register remains available in the legacy resources.','Ο πλήρης κατάλογος πηγών των συντηρητών παραμένει διαθέσιμος στους παλαιότερους πόρους.'))+link(lang+'/sources.html','sources.html',t('Full source register (mixed language)','Πλήρης κατάλογος πηγών (μικτή γλώσσα)'))
        write(lang,'sources.html',t('References','Πηγές'),sourcebody,side=nav_side)
        fields=report[lang]['fields_missing']; body=paragraph(t('Counts are field-presence indicators, not a certification of correctness. A missing field may be inapplicable and still needs review.','Οι μετρήσεις αφορούν την παρουσία πεδίων, όχι πιστοποίηση ορθότητας. Ένα ελλιπές πεδίο μπορεί να μην εφαρμόζεται και χρειάζεται έλεγχο.'))+'<table><thead><tr><th>'+t('Field','Πεδίο')+'</th><th>'+t('Entries needing review','Λήμματα προς έλεγχο')+'</th></tr></thead><tbody>'+''.join('<tr><td>'+esc(t(*gap_names[k]))+'</td><td>'+str(v)+'</td></tr>' for k,v in sorted(fields.items()))+'</tbody></table>'
        write(lang,'coverage.html',t('Documentation coverage','Κάλυψη τεκμηρίωσης'),body,side=nav_side)
        write(lang,'search.html',t('Search the manual','Αναζήτηση εγχειριδίου'),f'<p>{t("Search by C name, full or short Greek name, description or header.","Αναζήτηση με όνομα C, πλήρη ή σύντομη ελληνική γραφή, περιγραφή ή κεφαλίδα.")}</p><label for="manual-query">{t("Query","Όρος")}</label> <input type="search" id="manual-query"><p id="search-count" role="status"></p><ul id="manual-results" class="index-list"></ul><script src="../search-index.js"></script><script src="../manual-search.js"></script><noscript><p>{t("JavaScript is required for offline search; use the indexes instead.","Η αναζήτηση εκτός σύνδεσης απαιτεί JavaScript· χρησιμοποιήστε τα ευρετήρια.")}</p></noscript>',side=nav_side)
        # The localized learning and tool guides are authored separately from the legacy content.
        from manual_lessons import guides_for
        for page,title,content in guides_for(lang,block,pair,section,lambda dest,label:L("index.html",dest,label)):
            write(lang,page,title,content,side=nav_side)
    (site/'manual-coverage.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    for name in ('manual.css','manual-theme.js','manual-search.js','manual-community.js'):
        (site/name).write_text((ROOT/'docs/manual-assets'/name).read_text(encoding='utf-8'),encoding='utf-8')
