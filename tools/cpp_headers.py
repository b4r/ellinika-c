"""One bilingual guide per C++23 header in N4950 tables 24 and 25."""
from html import escape
from cpp_vocabulary import member_path, headers_for


# Keep <algorithm> usable on a phone. Match by unqualified name so an
# iterator-based function and its range counterpart appear next to each other.
GROUPS = [
    ('find', 'Find and count', 'Αναζήτηση και καταμέτρηση',
     'all_of any_of none_of find find_if find_if_not find_end find_first_of '
     'adjacent_find count count_if search search_n contains contains_subrange '
     'find_last find_last_if find_last_if_not'),
    ('compare', 'Compare sequences', 'Σύγκριση ακολουθιών',
     'mismatch equal is_permutation starts_with ends_with lexicographical_compare '
     'lexicographical_compare_three_way'),
    ('apply', 'Visit, transform and fold', 'Επίσκεψη, μετασχηματισμός και σύμπτυξη',
     'for_each for_each_n transform fold_left fold_left_first fold_right '
     'fold_right_last fold_left_with_iter fold_left_first_with_iter'),
    ('copy', 'Copy, move and exchange', 'Αντιγραφή, μετακίνηση και ανταλλαγή',
     'copy copy_n copy_if copy_backward move move_backward swap_ranges iter_swap'),
    ('modify', 'Fill, replace and remove', 'Συμπλήρωση, αντικατάσταση και αφαίρεση',
     'fill fill_n generate generate_n replace replace_if replace_copy replace_copy_if '
     'remove remove_if remove_copy remove_copy_if unique unique_copy'),
    ('reorder', 'Rearrange and sample', 'Αναδιάταξη και δειγματοληψία',
     'reverse reverse_copy rotate rotate_copy sample shuffle shift_left shift_right '
     'next_permutation prev_permutation'),
    ('sort', 'Sort and select', 'Ταξινόμηση και επιλογή',
     'sort stable_sort partial_sort partial_sort_copy is_sorted is_sorted_until nth_element'),
    ('bounds', 'Bounds and partitioning', 'Όρια και διαχωρισμός',
     'lower_bound upper_bound equal_range binary_search is_partitioned partition '
     'stable_partition partition_copy partition_point'),
    ('merge', 'Merge sorted sequences', 'Συγχώνευση ταξινομημένων ακολουθιών',
     'merge inplace_merge includes set_union set_intersection set_difference set_symmetric_difference'),
    ('heap', 'Work with heaps', 'Πράξεις σε σωρούς',
     'push_heap pop_heap make_heap sort_heap is_heap is_heap_until'),
    ('extremes', 'Minimum, maximum and limits', 'Ελάχιστο, μέγιστο και περιορισμός τιμών',
     'min max minmax min_element max_element minmax_element clamp'),
]
FAMILY = {word: group[0] for group in GROUPS for word in group[3].split()}


def base(row):
    return row['c'].split('::')[-1]


MATH_GROUPS = (
    ('angles', 'Angles and hyperbolic functions', 'Γωνίες και υπερβολικές συναρτήσεις',
     'acos asin atan atan2 cos sin tan acosh asinh atanh cosh sinh tanh'),
    ('powers', 'Powers, roots and logarithms', 'Δυνάμεις, ρίζες και λογάριθμοι',
     'exp exp2 expm1 log log10 log1p log2 logb ilogb pow sqrt cbrt hypot'),
    ('rounding', 'Rounding and remainders', 'Στρογγυλοποίηση και υπόλοιπα',
     'ceil floor nearbyint rint lrint llrint round lround llround trunc fmod remainder remquo modf'),
    ('scaling', 'Scaling, sign and arithmetic', 'Κλίμακα, πρόσημο και αριθμητικές πράξεις',
     'frexp ldexp scalbn scalbln abs fabs copysign nextafter nexttoward fdim fmin fmax fma lerp'),
    ('tests', 'Classification and comparison', 'Ταξινόμηση και σύγκριση τιμών',
     'float_t double_t nan fpclassify isfinite isinf isnan isnormal signbit isgreater '
     'isgreaterequal isless islessequal islessgreater isunordered'),
    ('special', 'Special functions', 'Ειδικές συναρτήσεις',
     'erf erfc lgamma tgamma assoc_laguerre assoc_legendre beta comp_ellint_1 comp_ellint_2 '
     'comp_ellint_3 cyl_bessel_i cyl_bessel_j cyl_bessel_k cyl_neumann ellint_1 ellint_2 '
     'ellint_3 expint hermite laguerre legendre riemann_zeta sph_bessel sph_legendre sph_neumann'),
)
MATH_FAMILY = {word+suffix: key for key, _, _, words in MATH_GROUPS
               for word in words.split() for suffix in ('', 'f', 'l')}


def math_table(rows, t, section, paragraph, block):
    by_name = {base(m):m for m in rows}
    intro = paragraph(t(
        'The unsuffixed C++ function can select an overload from the argument types. A suffix f selects float and a suffix l selects long double. The three calls below all discard the fractional part toward zero. The dashes in the table mark missing suffixes.',
        'Στη C++ η συνάρτηση χωρίς κατάληξη μπορεί να επιλέξει υπερφόρτωση με βάση τους τύπους των ορισμάτων. Η κατάληξη f επιλέγει float και η l επιλέγει long double. Οι τρεις κλήσεις αποκόπτουν το κλασματικό μέρος προς το μηδέν. Η παύλα δηλώνει ότι δεν υπάρχει αντίστοιχη κατάληξη.'))
    intro += block('auto a = std::trunc(-2.75);\nauto b = std::truncf(-2.75F);\nauto c = std::truncl(-2.75L);')
    intro += paragraph(t(
        'In the Greek forms, the new prefix β_ stands for βιβλιοθήκη. For example, `τυπ::β_αποκ_ε(-2.75L)` means `std::truncl(-2.75L)`. The C spelling is `αποκ_ε(-2.75L)`.',
        'Το νέο πρόθεμα β_ σημαίνει βιβλιοθήκη. Για παράδειγμα, το `τυπ::β_αποκ_ε(-2.75L)` αντιστοιχεί στο `std::truncl(-2.75L)`. Στη C γράφουμε `αποκ_ε(-2.75L)`.'))
    body = section('names',t('Choosing a precision','Επιλογή ακρίβειας'),intro)
    shown = set()

    def cell(name):
        item = by_name.get(name)
        if not item:
            return '<td>—</td>'
        shown.add(name)
        label = ' · '+item['standard'] if item.get('standard','C++17') != 'C++17' else ''
        return (f'<td><a href="../{member_path(item)}"><code>{name}</code></a><br>'
                f'<code>{item["short"]}</code>{label}</td>')

    for key,en,el,words in MATH_GROUPS:
        table = ('<table class="algorithm-list"><thead><tr><th scope="col">'+
                 t('Base name','Βασικό όνομα')+'</th><th scope="col">f</th><th scope="col">l</th></tr></thead><tbody>')
        for word in words.split():
            table += '<tr>'+''.join(cell(word+s) for s in ('','f','l'))+'</tr>'
        body += section(key,t(en,el),table+'</tbody></table>')
    if shown != set(by_name):
        raise ValueError(f'Update cmath groups for {set(by_name)-shown}')
    return body



def trait_group(row):
    from cpp_coverage import TRAIT_TRANSFORMS
    name = row['c'][5:].removesuffix('_v').removesuffix('_t')
    if name in TRAIT_TRANSFORMS or name in ('basic_common_reference','void'):
        return 'transform'
    if any(part in name for part in ('construct','assign','destruct','swapp','temporary')):
        return 'lifetime'
    if name.startswith(('is_invoc','is_nothrow_invoc','is_same','is_base','is_convert',
                        'is_nothrow_convert','is_layout','is_correspond','is_pointer_inter')):
        return 'relationships'
    if name in ('extent','rank','alignment_of','is_bounded_array','is_unbounded_array'):
        return 'dimensions'
    if name in ('integral_constant','true_type','false_type','bool_constant','conjunction',
                'disjunction','negation','is_constant_evaluated'):
        return 'constants'
    return 'properties'


def traits_table(rows, t, section, paragraph, block):
    intro = paragraph(t(
        'A type trait answers a question about a type during compilation. In the first pair, `::value` reads a class member and `_v` names its value directly. In the second, `::type` selects a nested type and `_t` names that type directly.',
        'Μια ιδιότητα τύπου απαντά σε ερώτηση για έναν τύπο κατά τη μεταγλώττιση. Στο πρώτο ζεύγος το `::value` διαβάζει μέλος της κλάσης και το `_v` δίνει απευθείας την τιμή. Στο δεύτερο το `::type` επιλέγει ένθετο τύπο και το `_t` δίνει απευθείας αυτόν τον τύπο.'))
    intro += block('static_assert(std::is_pointer<int*>::value);\n'
                   'static_assert(std::is_pointer_v<int*>);\n\n'
                   'using A = std::remove_pointer<int*>::type;\n'
                   'using B = std::remove_pointer_t<int*>;\n'
                   'static_assert(std::is_same_v<A, B>);')
    intro += paragraph(t(
        'Select a name to open the paired examples. Use the spelling controls there to choose a Greek namespace and a full or short name independently.',
        'Επίλεξε όνομα για να ανοίξεις τα παραδείγματα στις δύο γραφές. Εκεί μπορείς να διαλέξεις ανεξάρτητα χώρο ονομάτων και πλήρες ή σύντομο ελληνικό όνομα.'))
    body = section('names',t('Values and types','Τιμές και τύποι'),intro)
    for key,en,el in [
            ('properties','Categories and properties','Κατηγορίες και ιδιότητες'),
            ('dimensions','Arrays and alignment','Πίνακες και ευθυγράμμιση'),
            ('lifetime','Construction, assignment and lifetime','Κατασκευή, ανάθεση και διάρκεια ζωής'),
            ('relationships','Relationships and calls','Σχέσεις και κλήσεις'),
            ('transform','Type transformations','Μετασχηματισμοί τύπων'),
            ('constants','Constants and logic','Σταθερές και λογική')]:
        group = [m for m in rows if trait_group(m)==key]
        members = {base(m):m for m in group}

        def cell(name):
            if name not in members:
                return '<td>—</td>'
            m = members[name]
            return (f'<td><a href="../{member_path(m)}"><code>{name}</code></a><br>'
                    f'<code>{m["short"]}</code> · {m.get("standard","C++17")}</td>')

        table = ('<table class="algorithm-list"><thead><tr><th scope="col">'+
                 t('Name','Όνομα')+'</th><th scope="col">'+t('Direct form','Άμεση μορφή')+
                 '</th></tr></thead><tbody>')
        for name in sorted(members):
            if name.endswith(('_t','_v')) and name[:-2] in members:
                continue
            alt = name+'_v' if name+'_v' in members else name+'_t'
            table += '<tr>'+cell(name)+cell(alt)+'</tr>'
        body += section(key,t(en,el),table+'</tbody></table>')
    return body


# Group names by the operation a reader wants to perform. Each row goes
# into the first matching section. Keep unclassified names visible.
TOPICS = {
    'atomic': [
        ('order', 'Memory ordering and fences', 'Σειρά προσπέλασης μνήμης και φραγμοί',
         lambda n: n.startswith('memory_order') or n.endswith('_fence') or n == 'kill_dependency'),
        ('flags', 'Flags', 'Σημαίες', lambda n: n.startswith('atomic_flag')),
        ('wait', 'Wait and notify', 'Αναμονή και ειδοποίηση',
         lambda n: n.startswith(('atomic_wait', 'atomic_notify'))),
        ('update', 'Read and update', 'Ανάγνωση και ενημέρωση',
         lambda n: n.startswith(('atomic_load', 'atomic_store', 'atomic_compare', 'atomic_fetch', 'atomic_exchange'))),
        ('types', 'Atomic types and lock freedom', 'Ατομικοί τύποι και λειτουργία χωρίς κλείδωμα', lambda n: True),
    ],
    'chrono': [
        ('calendar', 'Weekdays and months', 'Ημέρες εβδομάδας και μήνες', lambda n: n[0].isupper()),
        ('dates', 'Calendar dates', 'Ημερομηνίες',
         lambda n: n.startswith(('day', 'month', 'year', 'weekday', 'last')) and n not in ('days', 'months', 'years')),
        ('clock', 'Clocks and time points', 'Ρολόγια και χρονικές στιγμές',
         lambda n: 'clock' in n or n.startswith(('sys_', 'gps_', 'tai_', 'utc_', 'local_', 'file_', 'time_point'))),
        ('duration', 'Durations and time of day', 'Διάρκειες και ώρα της ημέρας', lambda n: True),
    ],
    'filesystem': [
        ('paths', 'Work with paths', 'Επεξεργασία διαδρομών',
         lambda n: n in {'path','absolute','canonical','weakly_canonical','current_path','equivalent',
                         'hash_value','relative','proximate','swap','temp_directory_path'}),
        ('directories', 'Browse directories', 'Περιήγηση σε καταλόγους',
         lambda n: n in {'begin','end','directory_iterator','recursive_directory_iterator','directory_entry','directory_options'}),
        ('change', 'Change files and permissions', 'Αλλαγές αρχείων και δικαιωμάτων',
         lambda n: n.startswith(('copy', 'create', 'perm', 'remove', 'rename', 'resize'))),
        ('inspect', 'Status, space and timestamps', 'Κατάσταση, χώρος και χρονικές σημάνσεις', lambda n: True),
    ],
}


def names_for_header(rows, t, section, paragraph, block, header):
    def item(e):
        name = escape(e['c'])
        return (f'<li><a href="../{member_path(e)}"><code>{name}</code></a> '
                f'<code class="alias">{e["greek"]}</code> · <code>{e["short"]}</code> '
                f'({e.get("standard","C++17")})</li>')

    if header in TOPICS:
        remaining = sorted(rows, key=lambda e:e['c'])
        sections = []
        for key, en, el, test in TOPICS[header]:
            group = [e for e in remaining if test(base(e))]
            if group:
                sections.append(section(key, t(en,el), '<ul>'+''.join(map(item, group))+'</ul>'))
                remaining = [e for e in remaining if e not in group]
        if remaining:
            raise ValueError(f'Unlisted names in <{header}>')
        return ''.join(sections)
    if header == 'cmath':
        return math_table(rows, t, section, paragraph, block)
    if header == 'type_traits':
        return traits_table(rows,t,section,paragraph,block)
    if header != 'algorithm':
        return section('names',t('Greek spellings','Ελληνικές γραφές'),
                       '<ul>'+''.join(map(item, sorted(rows,key=lambda e:e['c'])))+'</ul>')
    intro = paragraph(t(
        'For the array below, the first call searches from the first element up to, but excluding, the end. The second takes the whole array. Both results point at 4. For a missing value both equal the end, so check before reading.',
        'Στον παρακάτω πίνακα η πρώτη κλήση ψάχνει από το πρώτο στοιχείο μέχρι το τέλος, χωρίς να το περιλαμβάνει. Η δεύτερη δέχεται ολόκληρο τον πίνακα. Και οι δύο θέσεις δείχνουν στο 4. Αν η τιμή απουσιάζει, και οι δύο ισούνται με το τέλος, οπότε έλεγξε τη θέση πριν διαβάσεις.'))
    intro += block('int a[]{2, 4, 6};\nauto p = std::find(a, a + 3, 4);\nauto q = std::ranges::find(a, 4);  // C++20\nif (p != a + 3 && q == p) std::cout << *q;')
    intro += paragraph(t(
        'The two columns link to separate programs. A range algorithm may return several positions or a subrange. Check its result before reusing code from the other column.',
        'Οι δύο στήλες οδηγούν σε χωριστά προγράμματα. Ένας αλγόριθμος της ranges μπορεί να επιστρέψει πολλές θέσεις ή υποεύρος. Έλεγξε το αποτέλεσμα πριν χρησιμοποιήσεις κώδικα της άλλης στήλης.'))
    intro += paragraph(t(
        'With three arguments, std::move transfers a sequence into an existing destination. The one-argument form in <utility> is a cast. The ranges::move example shows both ways to move a sequence.',
        'Με τρία ορίσματα η std::move μεταφέρει μια ακολουθία σε υπάρχοντα προορισμό. Η μορφή με ένα όρισμα στην <utility> κάνει μετατροπή τύπου. Το παράδειγμα της ranges::move δείχνει και τους δύο τρόπους μεταφοράς μιας ακολουθίας.'))
    body = section('names', t('Iterators and ranges', 'Επαναλήπτες και εύρη'), intro)
    by_name = {e['c']:e for e in rows}
    if set(map(base,rows)) != FAMILY.keys():
        raise ValueError('Update the algorithm groups for this inventory')

    def cell(prefix, name):
        row = by_name.get(prefix+name)
        if not row:
            return '<td>—</td>'
        target = member_path(row)
        return (f'<td><a href="../{target}"><code>{name}</code></a>'
                f'<br><code>{row["short"]}</code> · {row.get("standard","C++17")}</td>')

    for anchor, en, el, group in GROUPS:
        table = ('<table class="algorithm-list"><thead><tr><th scope="col">std::</th>'
                 '<th scope="col">std::ranges::</th></tr></thead><tbody>')
        for name in group.split():
            table += '<tr>'+cell('std::',name)+cell('std::ranges::',name)+'</tr>'
        body += section(anchor,t(en,el),table+'</tbody></table>')
    return body


# Each link points to a checked example. A single method, such as get(),
# can do different things on a stream and on a smart pointer.
METHOD_GUIDES = {
    'vector': ('vector', 'storage'),
    'deque': ('sequence',),
    'array': ('array',),
    'list': ('list',),
    'map': ('bounds', 'map'),
    'unordered_map': ('hash',),
    'stack': ('stack',),
    'memory': ('unique', 'shared'),
    'thread': ('thread', 'calls-get-id'),
    'atomic': ('calls-load', 'calls-fetch-and', 'calls-compare-exchange-strong', 'calls-test-and-set'),
    'future': ('calls-get-future', 'calls-set-exception', 'calls-wait-for'),
    'stop_token': ('calls-get-token', 'calls-get-id'),
    'mutex': ('calls-try-lock',),
    'shared_mutex': ('calls-lock-shared',),
    'latch': ('calls-count-down',),
    'barrier': ('calls-arrive',),
    'semaphore': ('calls-acquire',),
    'filesystem': ('calls-filename', 'calls-root-name', 'calls-lexically-normal', 'calls-remove-filename'),
    'chrono': ('calls-time-since-epoch', 'calls-ok', 'calls-iso-encoding', 'calls-hours'),
    'string': ('text', 'calls-str'),
    'string_view': ('calls-remove-prefix', 'calls-find-first-of'),
    'sstream': ('calls-str', 'calls-read', 'calls-peek', 'calls-rdstate', 'calls-width'),
    'ios': ('calls-rdstate', 'calls-width'),
    'istream': ('calls-peek', 'calls-read', 'calls-rdstate'),
    'ostream': ('calls-read', 'calls-width'),
    'fstream': ('calls-is-open',),
    'system_error': ('calls-what',),
    'any': ('calls-index',),
    'variant': ('calls-index',),
    'optional': ('optional', 'calls-transform'),
    'expected': ('calls-error',),
}


def method_links(data, lang, keys, prefix):
    items = []
    for key in keys:
        example = data['cpp']['member_examples'][key]
        title = escape(example['title_'+lang])
        items.append(f'<li><a href="{prefix}#demo-{key}">{title}</a> · {example["standard"]}</li>')
    return '<ul>' + ''.join(items) + '</ul>'



def write_guides(data, lang, members, programs, t, write, section, paragraph, block):
    guides = data['cpp']['headers']
    samples = data['cpp']['examples']
    index = 'cpp-headers.html'
    label = t('C++ header guides', 'Οδηγοί κεφαλίδων C++')
    intro = paragraph(t(
        'Choose a header to see the Greek names available here and run a paired example. The mode column applies to the example. Your compiler and standard library determine which declarations are available.',
        'Διάλεξε κεφαλίδα για να δεις τα διαθέσιμα ελληνικά ονόματα και να εκτελέσεις ένα παράδειγμα και στις δύο γραφές. Η έκδοση αφορά το παράδειγμα. Οι διαθέσιμες δηλώσεις εξαρτώνται από τον μεταγλωττιστή και την τυπική βιβλιοθήκη.'))
    intro += block('ellinika-c features --std c++23 --json')
    intro += paragraph(t(
        'The list follows tables 24 and 25 of the C++23 working draft N4950. A guide can cover a subset of a header. Macros such as assert remain in their conventional form.',
        'Ο κατάλογος ακολουθεί τους πίνακες 24 και 25 του σχεδίου N4950 της C++23. Ένας οδηγός μπορεί να καλύπτει μέρος μιας κεφαλίδας. Μακροεντολές όπως η assert διατηρούν τη συμβατική γραφή.'))
    headings = [t('Header','Κεφαλίδα'), t('Example','Παράδειγμα'), 'C++', t('Names','Ονόματα')]
    table = '<div class="cpp-table"><table><thead><tr>' + ''.join('<th scope="col">'+x+'</th>' for x in headings)
    table += '</tr></thead><tbody>'
    names = sorted(guides)
    def path(h):
        return f'cpp-headers/{h}.html'
    for pos,h in enumerate(names):
        guide = guides[h]
        key = guide['example_id']
        meta = samples[key]
        title = escape(meta['title_'+lang])
        mode = meta.get('standard','C++17')
        rows = [e for e in members if h in headers_for(e)]
        table += (f'<tr><td><a href="{path(h)}"><code>&lt;{h}&gt;</code></a></td>'
                  f'<td>{title}</td><td>{mode}</td><td>{len(rows)}</td></tr>')
        body = paragraph(guide['intro_'+lang])
        body += block('ellinika-c cpp --header '+h+' --std '+mode.lower())
        nested = next((e for e in rows if e['c'].count('::')==2),None)
        if nested:
            greek, name = data['cpp']['namespace']['short']+'::'+nested['short'], nested['c']
            body += paragraph(t(
                f'A single Greek name can stand for a nested name. Here `{greek}` denotes `{name}`.',
                f'Ένα ελληνικό όνομα μπορεί να αντιστοιχεί σε ένθετο όνομα. Εδώ η γραφή `{greek}` δηλώνει το `{name}`.'))
        body += block(f'#include <{h}>\n#include <ellinika-c/ελληνικά.hpp>')
        if rows:
            body += names_for_header(rows,t,section,paragraph,block,h)
        else:
            body += paragraph(t('Use the native macro spelling shown below. Leave off the namespace prefix.',
                                'Χρησιμοποίησε την αρχική γραφή της μακροεντολής χωρίς πρόθεμα χώρου ονομάτων.'))
        if h in METHOD_GUIDES:
            body += section('calls', t('Related method examples', 'Σχετικά παραδείγματα μεθόδων'),
                            method_links(data, lang, METHOD_GUIDES[h], '../cpp-members.html'))
        if h in ('strstream','codecvt'):
            body += paragraph(t('This header is deprecated. Use it when maintaining older programs.',
                                'Η κεφαλίδα είναι παρωχημένη. Χρησιμοποίησέ την για συντήρηση παλαιότερων προγραμμάτων.'))
        if mode=='C++23':
            body += paragraph(t('Check the host before running this example. Some C++23 libraries still lack this facility.',
                                'Έλεγξε το σύστημά σου πριν εκτελέσεις το παράδειγμα. Ορισμένες βιβλιοθήκες C++23 δεν διαθέτουν ακόμη αυτή τη δυνατότητα.'))
        body += paragraph(t('Compile the example from the source directory.', 'Μεταγλώττισε το παράδειγμα από τον κατάλογο του πηγαίου κώδικα.'))
        body += block(f'ellinika-c compile examples/cpp-lib-{key}.cpp --std {mode.lower()} -o demo')
        body += programs[key] + '<script src="../../manual-cpp.js"></script>'
        body += section('practice',t('Try it','Δοκίμασέ το'),paragraph(guide['practice_'+lang]))
        adjacent = [(path(names[i]), '<'+names[i]+'>') for i in [pos-1,pos+1] if 0<=i<len(names)]
        write(lang,path(h),'<'+h+'>',body,crumb=[('cpp.html','C++'),(index,label)],prevnext=adjacent)
    write(lang,index,label,intro+table+'</tbody></table></div>',crumb=[('cpp.html','C++')])


def write_methods(data, lang, t, write, section, paragraph, block, output_block, token):
    from cpp_manual import ROOT, plain_example
    from cpp_vocabulary import entries
    methods = data['cpp']['members']
    code = (ROOT/'examples/cpp-members.cpp').read_text(encoding='utf-8')
    rows = entries(data) + methods
    plain = plain_example(data, rows, token, code)
    body = paragraph(t(
        'Choose the objects whose calls you want to translate. For example, give `--members=v,p` to translate `v.push_back(42)` and `p->size()`. Calls on other objects keep their original spelling.',
        'Διάλεξε τα αντικείμενα των οποίων θέλεις να μεταφράσεις τις κλήσεις. Με `--μέλη=v,p` μεταφράζονται οι `v.push_back(42)` και `p->size()`. Οι κλήσεις σε άλλα αντικείμενα κρατούν την αρχική γραφή.'))
    body += block('ellinika-c translate input.cpp --to greek --members=v,p -o output.cpp\n'
                  'ellinika-c translate output.cpp --to english\n'
                  'ellinika-c cpp .push_back --example\n'
                  'ellinika-c cpp .push_back --example=en')
    body += paragraph(t(
        'Selection is by variable spelling. The translator cannot tell two variables with the same spelling apart in different scopes. Use simple identifiers. Chained calls and indexed expressions are left alone.',
        'Η επιλογή βασίζεται στη γραφή του ονόματος. Ο μεταφραστής δεν διακρίνει ομώνυμες μεταβλητές σε διαφορετικές εμβέλειες. Χρησιμοποίησε απλά ονόματα. Οι αλυσιδωτές κλήσεις και οι εκφράσεις με δείκτη πίνακα μένουν ως έχουν.'))
    body += paragraph(t(
        'For handwritten code include `ellinika_members.hpp` last. It includes the basic vocabulary and defines all the method macros below. These spellings are reserved throughout the rest of the file, even outside calls. Keep the usual `ellinika.hpp` if you use them for your own identifiers.',
        'Σε δικό σου κώδικα βάλε τελευταία την `ellinika_members.hpp`. Περιλαμβάνει το βασικό λεξιλόγιο και ορίζει όλες τις παρακάτω μακροεντολές. Οι γραφές τους δεσμεύονται στο υπόλοιπο αρχείο ακόμη και εκτός κλήσεων. Κράτησε τη συνηθισμένη `ellinika.hpp` αν χρησιμοποιείς τέτοια ονόματα για δικά σου αναγνωριστικά.'))
    body += section('example', t('Append two integers','Προσθήκη δύο ακεραίων'),
        '<h3>Ελληνικά-C++</h3>'+block(code)+'<h3>C++</h3>'+block(plain)+
        '<h3>'+t('Expected output','Αναμενόμενη έξοδος')+'</h3>'+output_block('42\n',lang)+
        paragraph(t('Both calls append a value. The vector now has two elements, so reading its first and last elements is valid.',
                    'Και οι δύο κλήσεις προσθέτουν τιμή στο τέλος. Το διάνυσμα έχει πλέον δύο στοιχεία και μπορούμε να διαβάσουμε το πρώτο και το τελευταίο.')))
    # Keep the alphabetical method list and offer a shorter task index.
    topics = [
        ('Containers and iterators', 'Δοχεία και επαναλήπτες',
         ('vector', 'storage', 'sequence', 'array', 'list', 'bounds', 'map', 'hash', 'stack')),
        ('Text and streams', 'Κείμενο και ροές',
         ('text', 'calls-remove-prefix', 'calls-find-first-of', *METHOD_GUIDES['sstream'], 'calls-is-open')),
        ('Values and errors', 'Τιμές και σφάλματα',
         ('optional', 'calls-transform', 'calls-index', 'calls-error', 'calls-what')),
        ('Paths and filenames', 'Διαδρομές και ονόματα αρχείων', METHOD_GUIDES['filesystem']),
        ('Dates and durations', 'Ημερομηνίες και διάρκειες', METHOD_GUIDES['chrono']),
        ('Ownership and threads', 'Κυριότητα και νήματα',
         ('unique', 'shared', 'thread', *METHOD_GUIDES['stop_token'])),
        ('Atomic operations', 'Ατομικές πράξεις', METHOD_GUIDES['atomic']),
        ('Promises and futures', 'Υποσχέσεις και μελλοντικά αποτελέσματα', METHOD_GUIDES['future']),
        ('Locks and synchronization', 'Κλειδώματα και συγχρονισμός',
         (*METHOD_GUIDES['mutex'], *METHOD_GUIDES['shared_mutex'], *METHOD_GUIDES['latch'],
          *METHOD_GUIDES['barrier'], *METHOD_GUIDES['semaphore'])),
    ]
    listed = [key for _, _, keys in topics for key in keys]
    if sorted(listed) != sorted(data['cpp']['member_examples']):
        raise ValueError('List every method example once in the task index')
    body += section('tasks', t('Examples by task', 'Παραδείγματα ανά εργασία'),
        paragraph(t('The version next to each link applies to the whole example. A method can be available earlier on a particular type.',
                    'Η έκδοση δίπλα στον σύνδεσμο αφορά ολόκληρο το παράδειγμα. Μια μέθοδος μπορεί να είναι διαθέσιμη νωρίτερα για συγκεκριμένο τύπο.')) +
        ''.join('<h3>' + t(en,el) + '</h3>' + method_links(data, lang, keys, '')
                for en, el, keys in topics))

    head = ['C++',t('Full','Πλήρες'),t('Short','Σύντομο'),t('Purpose','Χρήση')]
    table = '<div class="cpp-table"><table><thead><tr>'+''.join('<th scope="col">'+x+'</th>' for x in head)+'</tr></thead><tbody>'
    for m in sorted(methods, key=lambda x:x['c']):
        table += f'<tr id="member-{m["c"]}">'+''.join('<td><code>.'+m[k]+'</code></td>' for k in ('c','greek','short'))
        key = m['example_id']
        demo = data['cpp']['member_examples'][key]
        label = demo['title_'+lang] + ' · ' + demo['standard']
        table += '<td>'+escape(m['summary_'+lang])+f'<br><a href="#demo-{key}">{escape(label)}</a></td></tr>'
    body += section('methods',t('Method spellings','Γραφές μεθόδων'),
        paragraph(t('Each macro expands to the original method name. Availability depends on the type and C++ mode. For example, map gained contains in C++20 and string in C++23.',
                    'Κάθε μακροεντολή αναπτύσσεται στο αρχικό όνομα της μεθόδου. Η διαθεσιμότητα εξαρτάται από τον τύπο και την έκδοση. Για παράδειγμα, η map απέκτησε τη contains στη C++20 και η string στη C++23.'))+table+'</tbody></table></div>')
    for key, demo in data['cpp']['member_examples'].items():
        path = f'examples/cpp-method-{key}.cpp'
        code = (ROOT/path).read_text(encoding='utf-8')
        plain = plain_example(data, rows, token, code)
        mode = demo['standard'].lower()
        body += section('demo-'+key, demo['title_'+lang],
            '<h3>Ελληνικά-C++</h3>'+block(code)+'<h3>C++</h3>'+block(plain)+
            '<h3>'+t('Expected output','Αναμενόμενη έξοδος')+'</h3>'+output_block(demo['expected'],lang)+
            paragraph(demo['why_'+lang])+block(f'ellinika-c compile {path} --std {mode} -o demo')+
            '<a href="#tasks">'+t('Examples by task','Παραδείγματα ανά εργασία')+'</a> · '+
            '<a href="#methods">'+t('Back to methods','Πίσω στις μεθόδους')+'</a>')
    write(lang,'cpp-members.html',t('Greek member calls','Κλήσεις μεθόδων στα ελληνικά'),body,crumb=[('cpp.html','C++')])
