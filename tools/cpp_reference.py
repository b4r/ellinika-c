"""Generate bilingual C++ language and library pages from the same examples and vocabulary."""
from cpp_manual import ROOT, plain_example
from cpp_vocabulary import entries, member_path
from vocabulary import spellings
from html import escape


def choices(ns, t):
    short, full = t('Short', 'Σύντομο'), t('Full', 'Πλήρες')
    return (f'<div class="cpp-choices" hidden><label>{t("Namespace", "Χώρος ονομάτων")}'
            f'<select id="cpp-prefix"><option>{ns["short"]}</option>'
            f'<option>{ns["greek"]}</option></select></label>'
            f'<label>{t("Library name", "Όνομα βιβλιοθήκης")}'
            f'<select id="cpp-spelling"><option value="short">{short}</option>'
            f'<option value="long">{full}</option></select></label></div>')


def write_reference(data, lang, t, write, section, paragraph, block, output_block, token):
    from cpp_coverage import c_counterparts
    from cpp_vocabulary import headers_for
    from manual_model import slug
    counterparts = c_counterparts(data)
    rows = entries(data)
    ns = data['cpp']['namespace']
    members = sorted((e for e in rows if e.get('header')), key=lambda e: e['c'])
    shorts = {e['short']: e for e in members}
    language = sorted((e for e in rows if not e.get('header')), key=lambda e:e['c'])
    programs, identifiers = {}, {}
    for key, meta in data['cpp']['examples'].items():
        src = (ROOT/'examples'/f'cpp-lib-{key}.cpp').read_text(encoding='utf-8')
        identifiers[key] = {m.group() for m in token.finditer(src) if m.group().isidentifier()}
        greek = block(src, shorts)
        if not (greek.count('data-prefix') == greek.count('data-short=') == src.count(ns['short'] + '::')):
            raise ValueError(f'Unexpected library spelling in {key}')
        plain = plain_example(data, rows, token, src)
        example = ('<h3>Ελληνικά-C++</h3>' + choices(ns, t) + greek +
                   '<h3>C++</h3>' + block(plain))
        if meta['stdin']:
            example += ('<h3>' + t('Input', 'Είσοδος') + '</h3>' + output_block(meta['stdin'], lang))
        label = (t('Standard output', 'Τυπική έξοδος') if meta.get('stderr') else
                 t('Expected output', 'Αναμενόμενη έξοδος'))
        example += '<h3>' + label + '</h3>' + output_block(meta['expected'], lang)
        if meta.get('stderr'):
            example += ('<h3>' + t('Standard error', 'Τυπική έξοδος σφαλμάτων') +
                        '</h3>' + output_block(meta['stderr'], lang))
        example += paragraph(meta['why_' + lang])
        programs[key] = section('example', meta['title_' + lang], example)
    from cpp_headers import write_guides, FAMILY, MATH_FAMILY, base, trait_group
    from cpp_headers import write_methods
    write_methods(data, lang, t, write, section, paragraph, block, output_block, token)
    write_guides(data, lang, members, programs, t, write, section, paragraph, block)
    for e in language + members:
        example = programs[e['example_id']]
        if e.get('header') and f'data-short="{e["short"]}"' not in example:
            raise ValueError(f'Example omits {e["c"]}')
        body = paragraph(e['summary_' + lang])
        mode = e.get('standard', 'C++17')
        command = f'ellinika-c compile examples/cpp-lib-{e["example_id"]}.cpp --std {mode.lower()} -o demo'
        export = f"ellinika-c cpp '{e['c']}' --example"
        body += paragraph(t(f'Run `{export}` to print the Greek example. Use `--example=en` for conventional C++.',
                            f'Η εντολή `{export}` εμφανίζει το ελληνικό παράδειγμα. Για συμβατική C++ βάλε `--example=en`.'))
        body += paragraph(t(f'Use {mode} or later. From the source directory, run `{command}`.',
                            f'Χρησιμοποίησε {mode} ή νεότερη έκδοση. Από τον κατάλογο του πηγαίου κώδικα εκτέλεσε `{command}`.'))
        if not e.get('header'):
            if not set(spellings(e)) & identifiers[e['example_id']]:
                raise ValueError(f'No Greek use of {e["c"]} in {e["example_id"]}')
            forms = ' · '.join(f'<code class="alias">{escape(n)}</code>' for n in spellings(e))
            body += section('spellings', t('Greek spellings', 'Ελληνικές γραφές'),
                            '<p>' + forms + ' → <code>' + escape(e['c']) + '</code></p>')
        else:
            pair = counterparts.get(e['c'][5:])
            if pair:
                other = pair[0]
                title = t('C spelling', 'Γραφή στη C')
                body += f'<p>{title} · <a href="../reference/{slug(other)}">{escape(other["c"])}</a>'
                body += ' · <code class="alias">'+escape(other.get('short') or other['greek'])+'</code></p>'
            if len(headers_for(e)) > 1:
                links = [f'<a href="../cpp-headers/{h}.html">&lt;{h}&gt;</a>' for h in headers_for(e)]
                body += '<p>'+t('Headers','Κεφαλίδες')+' · '+' · '.join(links)+'</p>'
            if e['c']=='std::remove':
                body += paragraph(t('In <cstdio> the one-argument overload takes a file path and returns a status code. The example below uses the three-argument algorithm in <algorithm>.',
                                    'Στην <cstdio> η συνάρτηση με ένα όρισμα δέχεται διαδρομή αρχείου και επιστρέφει κωδικό κατάστασης. Το παράδειγμα χρησιμοποιεί τον αλγόριθμο τριών ορισμάτων της <algorithm>.'))
            include = f'#include <{e["header"]}>\n'
            if e.get('extra_include'):
                include += f'#include <{e["extra_include"]}>\n'
                body += paragraph(t(
                    'Include both headers. With GCC 14 the declaration is visible through `<algorithm>`.',
                    'Συμπερίλαβε και τις δύο κεφαλίδες. Με το GCC 14 η δήλωση είναι ορατή μέσω της `<algorithm>`.'))
            body += block(include+'#include <ellinika-c/ελληνικά.hpp>')
            if e.get('call'):
                body += section('use',t('Use in this example','Χρήση στο παράδειγμα'),block(e['call']))
            if e.get('result_'+lang):
                body += section('result',t('Result of this form','Αποτέλεσμα αυτής της μορφής'),
                                paragraph(e['result_'+lang]))
            if e['header']=='algorithm' or e.get('also_in')=='algorithm':
                name = base(e)
                other = ('std::' if e['c'].startswith('std::ranges::') else 'std::ranges::') + name
                peer = next((m for m in members if m['c']==other),None)
                if peer:
                    link = member_path(peer).split('/')[-1]
                    body += '<p>'+t('Compare with','Σύγκρινε με')+f' <a href="{link}"><code>{other}</code></a></p>'
                if name=='move':
                    body += paragraph(t(
                        'The three-argument `std::move` in `<algorithm>` transfers a sequence. The one-argument `std::move` in `<utility>` casts its argument to an rvalue reference.',
                        'Η `std::move` της `<algorithm>` με τρία ορίσματα μεταφέρει μια ακολουθία. Η `std::move` της `<utility>` με ένα όρισμα μετατρέπει το όρισμα σε αναφορά σε rvalue.'))
            forms = '<ul class="cpp-forms">' + ''.join(
                f'<li><code class="alias">{prefix}::{name}</code></li>'
                for prefix in spellings(ns) for name in spellings(e)) + '</ul>'
            body += section('spellings', t('Greek spellings', 'Ελληνικές γραφές'),
                paragraph(t('Choose the namespace and the library name independently. All four combinations refer to the same C++ name.',
                            'Διάλεξε ανεξάρτητα τη γραφή του χώρου ονομάτων και του ονόματος της βιβλιοθήκης. Οι τέσσερις συνδυασμοί αντιστοιχούν στο ίδιο όνομα της C++.')) +
                forms + paragraph(t(
                    f'You can also write `{e["greek"]}` or `{e["short"]}` alone. Each macro already includes `std::`, so leave off the English prefix.',
                    f'Μπορείς επίσης να γράψεις σκέτο `{e["greek"]}` ή `{e["short"]}`. Η μακροεντολή περιλαμβάνει ήδη το `std::`, οπότε παράλειψε το αγγλικό πρόθεμα.')))
        body += example + '<script src="../../manual-cpp.js"></script>'
        group = members if e.get('header') else language
        pos = group.index(e)
        neighbors = []
        if pos:
            neighbors.append((member_path(group[pos-1]), '‹ ' + group[pos-1]['c']))
        if pos+1 < len(group):
            neighbors.append((member_path(group[pos+1]), group[pos+1]['c'] + ' ›'))
        related = [(member_path(other), other['c']) for other in rows
                   if (e.get('header') and other.get('header') == e['header'])
                   or other['example_id'] == e['example_id']]
        if e.get('header')=='cmath':
            related = [(member_path(other),other['c']) for other in members
                       if 'cmath' in headers_for(other) and MATH_FAMILY[base(other)]==MATH_FAMILY[base(e)]]
        if e.get('header')=='type_traits':
            related = [(member_path(other),other['c']) for other in members
                       if other['header']=='type_traits' and trait_group(other)==trait_group(e)]
        if e.get('header')=='algorithm':
            related = [(member_path(other),other['c']) for other in members
                       if 'algorithm' in (other['header'],other.get('also_in'))
                       and FAMILY[base(other)]==FAMILY[base(e)]]
        if e.get('header'):
            crumb = (f'cpp-headers/{e["header"]}.html', '<' + e['header'] + '>')
        elif e['c'] in data['cpp']['shared'].values():
            crumb = ('cpp.html#shared', t('Names shared with C', 'Κοινά ονόματα με τη C'))
        else:
            crumb = ('cpp.html#keywords', t('C++ keywords', 'Λέξεις κλειδιά της C++'))
        write(lang, member_path(e), e['c'], body, crumb=[('cpp.html', 'C++'), crumb],
              side=[(t('Related names', 'Σχετικά ονόματα'), related)], prevnext=neighbors)
