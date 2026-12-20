"""Generate bilingual C++ member pages from the same examples and vocabulary."""
from cpp_manual import ROOT, plain_example
from cpp_vocabulary import entries, member_path
from vocabulary import spellings


def choices(ns, t):
    short, full = t('Short', 'Σύντομο'), t('Full', 'Πλήρες')
    return (f'<div class="cpp-choices" hidden><label>{t("Namespace", "Χώρος ονομάτων")}'
            f'<select id="cpp-prefix"><option>{ns["short"]}</option>'
            f'<option>{ns["greek"]}</option></select></label>'
            f'<label>{t("Library name", "Όνομα βιβλιοθήκης")}'
            f'<select id="cpp-spelling"><option value="short">{short}</option>'
            f'<option value="long">{full}</option></select></label></div>')


def write_reference(data, lang, t, write, section, paragraph, block, output_block, token):
    rows = entries(data)
    ns = data['cpp']['namespace']
    members = sorted((e for e in rows if e.get('header')), key=lambda e: e['c'])
    shorts = {e['short']: e for e in members}
    programs = {}
    for key, meta in data['cpp']['examples'].items():
        src = (ROOT/'examples'/f'cpp-lib-{key}.cpp').read_text(encoding='utf-8')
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
    for i, e in enumerate(members):
        example = programs[e['example_id']]
        if f'data-short="{e["short"]}"' not in example:
            raise ValueError(f'Example omits {e["c"]}')
        body = paragraph(e['summary_' + lang])
        body += block(f'#include <{e["header"]}>\n#include <ellinika-c/ελληνικά.hpp>')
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
        neighbors = []
        if i:
            neighbors.append((member_path(members[i-1]), '‹ ' + members[i-1]['c']))
        if i+1 < len(members):
            neighbors.append((member_path(members[i+1]), members[i+1]['c'] + ' ›'))
        related = [(member_path(other), other['c']) for other in members
                   if other['header'] == e['header'] or other['example_id'] == e['example_id']]
        write(lang, member_path(e), e['c'], body,
              crumb=[('cpp.html', 'C++'), ('cpp.html#library', t('Standard library', 'Τυπική βιβλιοθήκη'))],
              side=[(t('Related names', 'Σχετικά ονόματα'), related)], prevnext=neighbors)
