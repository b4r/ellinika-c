"""Shared, lossless plain-text reference model for CLI and man exports."""
import re

def slug(e):
    """Keep distinct filenames for PRIb and PRIB on case-insensitive volumes."""
    name = e['id'].replace('_', '-')
    if name.startswith('PRIB'):
        name += '-uppercase'
    return name + '.html'

def english_summary(e):
    s=e.get('summary_en','')
    return s if s and not re.search(r'[\u0370-\u03ff\u1f00-\u1fff]',s) else ''

def sections(e):
    missing='English translation pending / Εκκρεμεί αγγλική μετάφραση.'
    yield 'Description / Περιγραφή', e.get('summary_el','')+'\nEN: '+(english_summary(e) or missing)
    if e.get('short'):
        yield 'Short form / Σύντομη γραφή', e['short']+' → '+e['c']
    if e.get('legacy_greek'):
        title = ('Compatibility spelling / Παλαιότερη γραφή' if e.get('aliasable',True)
                 else 'Previous term / Παλαιότερος όρος')
        yield title, e['legacy_greek']+' → '+e['c']
    for key,label in [('syntax','Greek syntax / Ελληνική σύνταξη'),('c_declaration','C synopsis / Σύνοψη C')]:
        if e.get(key): yield label,e[key]
    if e.get('params'):
        yield 'Parameters / Παράμετροι','\n'.join(f'{a}: {b}' for a,b in e['params'])
    for key,label in [('returns','Return value / Τιμή επιστροφής')]:
        if e.get(key+'_el') or e.get(key+'_en'):
            yield label,'\n'.join(f'{lang.upper()}: {e[key+"_"+lang]}' for lang in ('el','en') if e.get(key+'_'+lang))
    examples=e.get('examples') or ([{'code':e['example']}] if e.get('example') else [])
    for i,ex in enumerate(examples,1):
        lines=[ex.get('title') or ' / '.join(filter(None,[ex.get('title_en'),ex.get('title_el')]))]
        if ex.get('standard'): lines.append(ex['standard'].upper())
        for k,label in [('code','Ελληνικά-C'),('c_code','C'),('stdin','Standard input / Τυπική είσοδος'),('expected','Expected stdout / Αναμενόμενη έξοδος'),('expected_stderr','Expected stderr / Αναμενόμενα διαγνωστικά'),('expected_scope','Output conditions / Προϋποθέσεις εξόδου'),('why_el','Γιατί'),('why_en','Why')]:
            if k in ex and (ex[k] or k=='expected' and ex.get('expected_verified')):
                lines += [label+':',ex[k] or '(empty / κενή)']
        if ex.get('alternate_stdout'):
            lines += ['Other valid output / Άλλη έγκυρη έξοδος', *ex['alternate_stdout']]
        if not ex.get('c_code'): lines.append('Fragment / Απόσπασμα (not a standalone program / όχι αυτοτελές πρόγραμμα).')
        yield f'Example {i} / Παράδειγμα {i}', '\n'.join(lines)
    for key,label in [('notes','Notes / Σημειώσεις'),('warning','Warnings / Προειδοποιήσεις'),('portability','Portability / Φορητότητα'),('history','History / Ιστορία'),('exercises','Practice / Εξάσκηση')]:
        if key=='notes' and any(all(x.get('why_'+l)==e.get('notes_'+l) for l in ('en','el')) for x in examples):continue
        if e.get(key+'_el') or e.get(key+'_en'):
            yield label,'\n'.join(f'{lang.upper()}: {e[key+"_"+lang]}' for lang in ('el','en') if e.get(key+'_'+lang))
    if e.get('related'): yield 'See also / Δείτε επίσης', ', '.join(e['related'])
    yield 'References / Πηγές', 'Project source register / Κατάλογος πηγών: docs/SOURCES.md\nISO C profile / Προφίλ: '+e['standard']+'\n'+ ('Header / Κεφαλίδα: <'+e['header']+'>' if e.get('header') else 'Language / Γλώσσα')

def manual_text(e):
    return '\n'.join('\n'+label+':\n'+body+'\n' for label,body in sections(e))
