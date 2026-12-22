"""Both editions use the same runnable C++ examples and alias table."""
from pathlib import Path
from html import escape
import re
from cpp_vocabulary import entries, anchor, member_path
from vocabulary import spellings

ROOT = Path(__file__).resolve().parents[1]
LESSONS = [
    ('hello', 'Γεια σου, C++!\n',
     'Write to a stream', 'Εκτύπωση σε ροή',
     'The program starts at `κύρια`. The `<<` operator sends the string to `ροή_εξόδου` (`std::cout`). The final `\\n` starts a new line. Returning zero signals success.',
     'Το πρόγραμμα ξεκινά από την `κύρια`. Ο τελεστής `<<` στέλνει τη συμβολοσειρά στη `ροή_εξόδου` (`std::cout`). Το `\\n` αλλάζει γραμμή. Η τιμή επιστροφής μηδέν δηλώνει επιτυχία.'),
    ('references', '42\n',
     'Change a variable by reference', 'Αλλαγή μεταβλητής μέσω αναφοράς',
     'In `ακ& value`, `&` declares a reference. During this call `value` is another name for `count`. The caller passes `count` directly. Adding one with `++value` changes 41 to 42. Remove `&` and the function increments a copy, so the program prints 41.',
     'Στη δήλωση `ακ& value`, το `&` δηλώνει αναφορά. Στην κλήση αυτή το `value` είναι άλλο όνομα για το `count`. Περνάμε απευθείας το `count`. Η εντολή `++value` αυξάνει την τιμή από 41 σε 42. Αν αφαιρέσεις το `&`, η συνάρτηση αυξάνει ένα αντίγραφο και το πρόγραμμα τυπώνει 41.'),
    ('vector', '12\n',
     'Visit every element', 'Επανάληψη για κάθε στοιχείο',
     'The type between `<` and `>` tells the vector what it holds. Braces supply three initial values. On each pass the loop copies the next element into `n`. Here `αυτόματος` deduces `int`. The running total goes from 0 to 2, 6 and 12.',
     'Ο τύπος ανάμεσα στα `<` και `>` καθορίζει τι περιέχει το διάνυσμα. Τα άγκιστρα δίνουν τρεις αρχικές τιμές. Σε κάθε επανάληψη το επόμενο στοιχείο αντιγράφεται στο `n`. Με το `αυτόματος` ο μεταγλωττιστής συνάγει εδώ τον τύπο `int`. Το άθροισμα ξεκινά από 0 και γίνεται διαδοχικά 2, 6 και 12.'),
    ('class', '2\n',
     'Keep state in a class', 'Αποθήκευση κατάστασης σε κλάση',
     'Each `Counter` starts with its own `value` set to zero. The private member is accessible to the class methods. Outside the class, call the public method `next()` to add one. The trailing `σταθερός` on `read()` lets it read the counter without changing its value.',
     'Κάθε αντικείμενο `Counter` έχει τη δική του μεταβλητή `value` με αρχική τιμή μηδέν. Οι μέθοδοι της κλάσης έχουν πρόσβαση σε αυτό το ιδιωτικό μέλος. Έξω από την κλάση καλούμε τη δημόσια μέθοδο `next()` για να αυξήσουμε τον μετρητή κατά ένα. Το `σταθερός` μετά το `read()` δηλώνει ότι η μέθοδος διαβάζει την τιμή χωρίς να την αλλάζει.'),
    ('template', '42 haha\n',
     'Use a function template', 'Χρήση προτύπου συνάρτησης',
     'The compiler deduces `T` from each argument. With `21`, `+` adds integers. With `word`, it joins two strings. The parameter `σταθερός T&` binds to the argument without copying it and prevents changes through `x`.',
     'Ο μεταγλωττιστής συνάγει τον τύπο `T` από κάθε όρισμα. Με το `21`, το `+` προσθέτει ακεραίους. Με το `word`, ενώνει δύο συμβολοσειρές. Η παράμετρος `σταθερός T&` αναφέρεται στο όρισμα χωρίς να το αντιγράφει και δεν επιτρέπει αλλαγές μέσω του `x`.'),
    ('namespace', '42\n',
     'Qualify a name with τυπ::', 'Ο χώρος ονομάτων τυπ',
     'Read `τυπ::διάνυσμα` as “vector from the standard library”. The operator `::` selects a name in a scope. The range starts at `τυπ::αρχή_εύρους(values)` and ends just before `τυπ::τέλος_εύρους(values)`. Starting at 0, `τυπ::συσσώρευσε` adds 10, 12 and 20.',
     'Διάβασε το `τυπ::διάνυσμα` ως «διάνυσμα από την τυπική βιβλιοθήκη». Ο τελεστής `::` επιλέγει ένα όνομα μέσα σε μια εμβέλεια. Το εύρος αρχίζει στο `τυπ::αρχή_εύρους(values)` και σταματά πριν από το `τυπ::τέλος_εύρους(values)`. Η `τυπ::συσσώρευσε` ξεκινά από το 0 και προσθέτει 10, 12 και 20.'),
    ('words', '2\n',
     'Count words in a map', 'Καταμέτρηση λέξεων με χάρτη',
     'The stream reads one word at a time into `word`. Each word is a key in the map. The first lookup of a new key creates an integer with value zero. The prefix `++` then adds one. The word “ένα” occurs twice.',
     'Η ροή διαβάζει μία λέξη κάθε φορά και την αποθηκεύει στη μεταβλητή `word`. Κάθε λέξη είναι κλειδί στον χάρτη. Η πρώτη πρόσβαση σε νέο κλειδί δημιουργεί έναν ακέραιο με τιμή μηδέν. Το `++` αυξάνει την τιμή κατά ένα. Η λέξη «ένα» εμφανίζεται δύο φορές.'),
    ('numbers', '42\n',
     'Check three bases at compile time', 'Έλεγχος τριών βάσεων κατά τη μεταγλώττιση',
     'The digits are written in base 16, 8 and 2. Each spelling gives 42. A failed `στατική_βεβαίωση` stops compilation. Try changing the last binary digit to 1.',
     'Τα ψηφία γράφονται με βάση το 16, το 8 και το 2. Και οι τρεις γραφές δίνουν 42. Αν αποτύχει η `στατική_βεβαίωση`, η μεταγλώττιση σταματά. Δοκίμασε να αλλάξεις το τελευταίο δυαδικό ψηφίο σε 1.'),
    ('mixed', '1 2 3 4\n',
     'Mix full and short names', 'Συνδυασμός πλήρων και σύντομων ονομάτων',
     'Choose each side of `::` independently. The four lines below all write to `std::cout`. The first uses two full names. The second keeps the full namespace and shortens the stream name. The third shortens just the namespace. The last shortens both.',
     'Διάλεξε ανεξάρτητα τη γραφή σε κάθε πλευρά του `::`. Και οι τέσσερις γραμμές γράφουν στην ίδια ροή, τη `std::cout`. Η πρώτη χρησιμοποιεί δύο πλήρη ονόματα. Η δεύτερη συντομεύει μόνο το όνομα της ροής, η τρίτη μόνο τον χώρο ονομάτων και η τελευταία και τα δύο.'),
]


def plain_example(data, rows, token, src):
    """Expand only the names used in these examples, preserving quoted text."""
    for shim in ('ελληνικά.hpp', 'ellinika.hpp', 'ellinika_members.hpp'):
        src = src.replace(f'#include <ellinika-c/{shim}>\n', '')
    words = {n:e['c'] for e in rows for n in spellings(e)}
    namespaces = set(spellings(data['cpp']['namespace']))
    bases = {n:e['prefix'] for e in data['literals'] if 'prefix' in e for n in spellings(e)}
    result, last = [], 0
    for m in token.finditer(src):
        if m.start() < last:
            continue
        result.append(src[last:m.start()])
        word = m.group()
        last = m.end()
        if word in namespaces and src.startswith('::', last):
            # The next Greek macro already expands to std::member.
            last += 2
        elif word in bases:
            arg = re.match(r'\(([0-9A-Fa-f]+)\)',src[last:])
            if not arg:
                raise ValueError(f'Unsupported literal in example: {word}')
            result.append(bases[word] + arg[1])
            last += arg.end()
        else:
            result.append(words.get(word,word))
    return ''.join(result) + src[last:]


def render(data, lang, t, section, paragraph, block, output_block, token):
    rows = entries(data)
    body = ('<p><a href="#library">' + t('Browse the C++ standard library', 'Τυπική βιβλιοθήκη της C++') +
            '</a> · <a href="cpp/cout.html">' + t('Try all four forms of ', 'Δοκίμασε τις τέσσερις γραφές του ') +
            '<code>std::cout</code></a></p>')
    body += '<p><a href="cpp-headers.html">' + t('Explore all C++ headers and exercises', 'Όλες οι κεφαλίδες και οι ασκήσεις της C++') + '</a></p>'
    body += '<p><a href="cpp-members.html">' + t('Use Greek methods such as v.πρόσθεσε(42)', 'Μέθοδοι στα ελληνικά όπως v.πρόσθεσε(42)') + '</a></p>'
    body += paragraph(t('Select any C++ name in the tables for a worked example. Search for `c++ auto` to go straight to type deduction. Plain `auto` also finds the C entry.',
                        'Επίλεξε οποιοδήποτε όνομα C++ στους πίνακες για να δεις παράδειγμα με εξήγηση. Αναζήτησε `c++ auto` για την αυτόματη εξαγωγή τύπου. Με σκέτο `auto` θα βρεις και την καταχώριση της C.'))
    body += section('start', t('Compile a C++ program', 'Μεταγλώττιση προγράμματος C++'),
        paragraph(t('Save the first example as `hello.cpp` in UTF-8. Install a C++ compiler and its standard library. The driver uses `CXX` if set, for example `g++` or `clang++`. The CLI and C programs still build with a C compiler alone.',
                    'Αποθήκευσε το πρώτο παράδειγμα ως `hello.cpp` σε UTF-8. Εγκατάστησε μεταγλωττιστή C++ και την τυπική βιβλιοθήκη του. Αν έχεις ορίσει τη μεταβλητή `CXX`, το εργαλείο χρησιμοποιεί την τιμή της, για παράδειγμα `g++` ή `clang++`. Για το ίδιο το εργαλείο και τα προγράμματα C αρκεί μεταγλωττιστής C.')) +
        block('ellinika-c compile hello.cpp -o hello\n./hello') +
        paragraph(t('Use `.cpp`, `.cc`, `.cxx` or `.C` for C++17 by default. Choose `--std c++20` or `--std c++23` if supported. MSVC uses `/std:c++latest` for the latter. On Windows run `.\\hello.exe`.',
                    'Οι καταλήξεις `.cpp`, `.cc`, `.cxx` και `.C` επιλέγουν αυτόματα C++17. Μπορείς να δώσεις `--std c++20` ή `--std c++23` αν υποστηρίζεται. Για τη δεύτερη επιλογή ο MSVC χρησιμοποιεί `/std:c++latest`. Στα Windows εκτέλεσε `.\\hello.exe`.')) +
        paragraph(t('Include the required standard headers first. Use `ελληνικά.hpp` or `ellinika.hpp` for C++. Keep `ελληνικά.h` for C. The Greek names are preprocessor macros, so avoid reusing them as variable names.',
                    'Πρόσθεσε πρώτα τις απαραίτητες τυπικές κεφαλίδες. Για C++ χρησιμοποίησε `ελληνικά.hpp` ή `ellinika.hpp`. Η `ελληνικά.h` προορίζεται για C. Τα ελληνικά ονόματα είναι μακροεντολές του προεπεξεργαστή, οπότε απόφυγε να τα χρησιμοποιείς ως ονόματα μεταβλητών.')))
    body += section('reserved',t('What happened to register?', 'Τι έγινε με το register;'),
        paragraph(t('In C++17 and later, `register` is reserved and has no use as a storage specifier. Replace an old declaration such as `register int i = 0;` with `int i = 0;`. The C spelling remains available when writing C.',
                    'Από τη C++17 η λέξη `register` παραμένει δεσμευμένη χωρίς χρήση ως προσδιοριστής αποθήκευσης. Αντί για την παλιά δήλωση `register int i = 0;` γράψε `int i = 0;`. Η γραφή της C παραμένει διαθέσιμη σε κώδικα C.')))
    body += section('cpp-std', t('The standard namespace', 'Ο χώρος ονομάτων της τυπικής βιβλιοθήκης'),
        paragraph(t('Use `τυπική_βιβλιοθήκη::` or `τυπ::` with Greek library names. With `<vector>` included, `τυπ::διάνυσμα<ακ>`, `τυπ::διάν<ακ>` and `διάνυσμα<ακ>` all name `std::vector<int>`. You can also write `τυπ::vector<int>`.',
                    'Γράψε `τυπική_βιβλιοθήκη::` ή `τυπ::` πριν από ελληνικά ονόματα της βιβλιοθήκης. Με την κεφαλίδα `<vector>`, οι γραφές `τυπ::διάνυσμα<ακ>`, `τυπ::διάν<ακ>` και `διάνυσμα<ακ>` δηλώνουν τον ίδιο τύπο `std::vector<int>`. Μπορείς επίσης να γράψεις `τυπ::vector<int>`.')) +
        paragraph(t('Keep `std::` for English member names. Writing `std::διάνυσμα` would repeat `std::` because the Greek macro already includes it. The Greek namespace keeps this lookup local. It adds no declarations to `std`.',
                    'Με το `std::` χρησιμοποίησε αγγλικά ονόματα. Η γραφή `std::διάνυσμα` θα επαναλάμβανε το `std::` επειδή το περιέχει ήδη η ελληνική μακροεντολή. Ο ελληνικός χώρος ονομάτων περιορίζει την αναζήτηση στη δική του εμβέλεια και δεν προσθέτει δηλώσεις στον `std`.')))
    for slug, expected, en, el, desc_en, desc_el in LESSONS:
        src = (ROOT/'examples'/f'cpp-{slug}.cpp').read_text(encoding='utf-8')
        plain = plain_example(data, rows, token, src)
        body += section(slug, t(en, el), paragraph(t(desc_en, desc_el)) +
                        '<h3>Ελληνικά-C++</h3>' + block(src) + '<h3>C++</h3>' + block(plain) +
                        '<h3>' + t('Expected output', 'Αναμενόμενη έξοδος') + '</h3>' +
                        output_block(expected, lang))
    body += '<p><a href="numbers.html">' + t('Numeric literals in C and C++', 'Αριθμητικές σταθερές σε C και C++') + '</a></p>'
    body += section('tools', t('Look up a name', 'Αναζήτηση ονόματος'),
        block('ellinika-c cpp τυπ::διάνυσμα\nellinika-c cpp --header algorithm --std c++20\nellinika-c translate hello.cpp --to english -o plain.cpp\nellinika-c translate plain.cpp --to greek --short -o short.cpp\nellinika-c preprocess hello.cpp\nellinika-c explain hello.cpp\nellinika-c lint hello.cpp\nellinika-c portability hello.cpp --std c++20\nellinika-c features --std c++20 --json') +
        paragraph(t('Run `ellinika-c cpp` to list all names. Preprocessing expands macros and standard headers. Use `translate` in either direction. For example, `std::cout` becomes `τυπική_βιβλιοθήκη::ροή_εξόδου` or `τυπ::έξ_κ`. Use `explain`, `lint` and `portability` offline. Run `features --std c++23` to check your C++ compiler and library. C++ diagnostics come from the selected compiler.',
                    'Η εντολή `ellinika-c cpp` εμφανίζει όλα τα ονόματα. Η προεπεξεργασία αναπτύσσει τις μακροεντολές και τις τυπικές κεφαλίδες. Με την εντολή `translate` μεταφράζεις και προς τις δύο κατευθύνσεις. Για παράδειγμα, το `std::cout` γίνεται `τυπική_βιβλιοθήκη::ροή_εξόδου` ή `τυπ::έξ_κ`. Οι εντολές `explain`, `lint` και `portability` λειτουργούν τοπικά. Η `features --std c++23` ελέγχει τον μεταγλωττιστή και τη βιβλιοθήκη C++. Τα διαγνωστικά της C++ προέρχονται από τον επιλεγμένο μεταγλωττιστή.')))
    body += section('modes', t('Choosing a C++ mode', 'Επιλογή έκδοσης C++'),
        paragraph(t('The tables show the earliest mode supported by Ελληνικά-C for each name. C++17 is the default. Try parsing integers with `std::from_chars`, viewing an array with `std::span` or returning a value or error with `std::expected`. Run these commands from the source directory.',
                    'Οι πίνακες δείχνουν την πρώτη έκδοση που υποστηρίζει το Ελληνικά-C για κάθε όνομα. Η προεπιλογή είναι η C++17. Δοκίμασε να διαβάσεις ακεραίους με `std::from_chars`, να προσπελάσεις έναν πίνακα με `std::span` ή να επιστρέψεις τιμή ή σφάλμα με `std::expected`. Εκτέλεσε τις εντολές από τον κατάλογο του πηγαίου κώδικα.')) +
        block('ellinika-c compile examples/cpp-lib-parse.cpp -o parse\nellinika-c compile examples/cpp-lib-span.cpp --std c++20 -o span\nellinika-c compile examples/cpp-lib-expected.cpp --std c++23 -o expected'))
    for key, title, group in [
        ('shared', t('Names shared with C', 'Κοινά ονόματα με τη C'), rows[:len(data['cpp']['shared'])]),
        ('keywords', t('C++ keywords and specifiers', 'Λέξεις κλειδιά και προσδιοριστές της C++'), [e for e in data['cpp']['entries'] if not e.get('header')]),
        ('library', t('Standard library', 'Τυπική βιβλιοθήκη'), [e for e in rows if e.get('header')])]:
        head = ['C++', t('Full name', 'Πλήρες όνομα'), t('Short form', 'Σύντομη γραφή'), t('Minimum mode', 'Ελάχιστη έκδοση')]
        if key == 'library':
            head.append(t('Header', 'Κεφαλίδα'))
        table = f'<div class="cpp-table" tabindex="0" role="region" aria-label="{escape(title)}"><table><thead><tr>' + ''.join('<th scope="col">'+v+'</th>' for v in head) + '</tr></thead><tbody>'
        for e in sorted(group, key=lambda x:x['c']):
            values = [e['c'], e['greek'], e.get('short') or '—', e.get('standard', 'C++17')]
            if e.get('header'):
                values.append('<' + e['header'] + '>')
            row_tag = '<tr>' if key == 'shared' else f'<tr id="{anchor(e)}">'
            cells = ['<code>' + escape(v) + '</code>' for v in values]
            if e.get('header'):
                cells[-1] = f'<a href="cpp-headers/{e["header"]}.html">{cells[-1]}</a>'
            cells[0] = f'<a href="{member_path(e)}">{cells[0]}</a>'
            table += row_tag + ''.join('<td>' + v + '</td>' for v in cells) + '</tr>'
            if key != 'library':
                table += f'<tr class="cpp-meaning"><td colspan="{len(head)}">' + paragraph(e['summary_' + lang]) + '</td></tr>'
        body += section(key, title, table + '</tbody></table></div>')
    return body
