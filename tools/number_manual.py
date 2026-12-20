"""Bilingual numeric notation guide, shared by C and C++."""
from pathlib import Path
from literals import native

ROOT = Path(__file__).resolve().parents[1]


def render(data, lang, t, section, paragraph, block, output):
    def p(en, el):
        return paragraph(t(en, el))

    def row(e):
        vals = [native(e)] + [e[key]+'('+e['example']+')' for key in ('greek','short')]
        return '<tr id="'+e['id']+'">' + ''.join('<td><code>'+v+'</code></td>' for v in vals) + '</tr>'

    def table(decimal):
        labels = [t('C spelling', 'Γραφή σε C') if decimal else 'C / C++',
                  t('Greek', 'Ελληνικά'), t('Short form', 'Σύντομη γραφή')]
        return ('<table><thead><tr>' + ''.join('<th scope="col">'+v+'</th>' for v in labels) +
                '</tr></thead><tbody>' + ''.join(row(e) for e in data['literals'] if ('suffix' in e) == decimal) +
                '</tbody></table>')

    body = section('bases', t('One integer, four ways to write it', 'Ένας ακέραιος, τέσσερις γραφές'),
        p('The decimal number `42` is `0x2a` in hexadecimal, `052` in octal and `0b101010` in binary. The prefix tells the compiler how to read the digits. All four expressions have the same value.',
          'Ο δεκαδικός αριθμός `42` γράφεται `0x2a` στο δεκαεξαδικό σύστημα, `052` στο οκταδικό και `0b101010` στο δυαδικό. Το πρόθεμα δείχνει στον μεταγλωττιστή πώς να διαβάσει τα ψηφία. Και οι τέσσερις εκφράσεις έχουν την ίδια τιμή.') +
        table(False) +
        p('Use `0x` or `0X` with digits 0–9 and letters A–F or a–f. In `0x0ab3` the first zero after `x` adds no value. The remaining digits give 10 × 256 + 11 × 16 + 3 = 2739.',
          'Με `0x` ή `0X` χρησιμοποίησε ψηφία 0–9 και γράμματα A–F ή a–f. Στο `0x0ab3` το πρώτο μηδέν μετά το `x` δεν αλλάζει την τιμή. Τα υπόλοιπα ψηφία δίνουν 10 × 256 + 11 × 16 + 3 = 2739.') +
        p('A leading zero selects octal for integer constants. Thus `010` is eight, `10` is ten and `08` is invalid. The binary prefix `0b` or `0B` is standard from C23 and C++14. A strict C17 compiler can reject it. Use `β16(2a)` or `β8(52)` there.',
          'Το αρχικό μηδέν δηλώνει οκταδική γραφή στους ακεραίους. Έτσι `010` σημαίνει οκτώ, `10` σημαίνει δέκα και το `08` είναι άκυρο. Το πρόθεμα `0b` ή `0B` ανήκει στο πρότυπο από τη C23 και τη C++14. Σε αυστηρή λειτουργία C17 μπορεί να απορριφθεί. Εκεί χρησιμοποίησε `β16(2a)` ή `β8(52)`.') +
        p('Pass just the digits, without a prefix. The preprocessor joins them to the prefix before compilation. Put a minus sign outside, as in `-β16(2a)`. For an unsigned constant use `β16(ffU)`. A string, variable or calculation needs a different operation.',
          'Δώσε μόνο τα ψηφία, χωρίς πρόθεμα. Ο προεπεξεργαστής τα ενώνει με το πρόθεμα πριν από τη μεταγλώττιση. Βάλε το αρνητικό πρόσημο έξω από τις παρενθέσεις, όπως στο `-β16(2a)`. Για απρόσημη σταθερά γράψε `β16(ffU)`. Οι συμβολοσειρές, οι μεταβλητές και οι υπολογισμοί απαιτούν διαφορετικό χειρισμό.'))
    greek = (ROOT/'examples/numbers.c').read_text(encoding='utf-8')
    ordinary = '''#include <stdio.h>

int main(void) {
    int hex = 0x0ab3;
    int oct = 052;
    int bin = 0b101010;
    printf("%d %d %d\\n", hex, oct, bin);
    return 0;
}
'''
    body += section('example', t('Read the result in decimal', 'Εκτύπωση σε δεκαδική μορφή'),
        p('Save either program as `numbers.c` and compile with `--std c23`. The format `%d` prints each integer in base ten.',
          'Αποθήκευσε ένα από τα δύο προγράμματα ως `numbers.c` και μεταγλώττισέ το με `--std c23`. Η μορφή `%d` τυπώνει κάθε ακέραιο στο δεκαδικό σύστημα.') +
        '<h3>Ελληνικά-C</h3>' + block(greek) + '<h3>C</h3>' + block(ordinary) +
        '<h3>'+t('Expected output','Αναμενόμενη έξοδος')+'</h3>'+output('2739 42 42\n',lang) +
        '<p><a href="cpp.html#numbers">'+t('Try the C++ version','Δοκίμασε την έκδοση σε C++')+'</a></p>')
    body += section('decimal', t('Decimal floating constants in C', 'Δεκαδικές σταθερές κινητής υποδιαστολής στη C'),
        p('A suffix follows the digits. An unsuffixed `1.0` has type `double`. On C implementations with decimal floating-point support, `DF` selects `_Decimal32`, `DD` selects `_Decimal64` and `DL` selects `_Decimal128`. These suffixes are outside standard C++.',
          'Η κατάληξη μπαίνει μετά τα ψηφία. Χωρίς κατάληξη το `1.0` έχει τύπο `double`. Σε υλοποιήσεις της C με υποστήριξη δεκαδικής κινητής υποδιαστολής, το `DF` επιλέγει `_Decimal32`, το `DD` επιλέγει `_Decimal64` και το `DL` επιλέγει `_Decimal128`. Οι καταλήξεις αυτές δεν ανήκουν στην τυπική C++.') +
        table(True) +
        p('Use a decimal point or exponent, for example `δ64(1.0)` or `δ64(1e0)`. The spelling `δ64(1)` would produce the invalid token `1DD`. The type name `δεκ64` declares a variable, while `δ64` writes a constant.',
          'Χρησιμοποίησε τελεία ή εκθέτη, για παράδειγμα `δ64(1.0)` ή `δ64(1e0)`. Το `δ64(1)` θα παρήγαγε το άκυρο `1DD`. Με το όνομα τύπου `δεκ64` δηλώνεις μεταβλητή, ενώ με το `δ64` γράφεις σταθερά.') +
        block('δεκ64 amount = δ64(0.10) + δ64(0.20);') +
        '<p><a href="reference/decimal64.html#examples">'+t('Run the decimal addition example','Δοκίμασε το παράδειγμα δεκαδικής πρόσθεσης')+'</a></p>')
    body += section('quantum',t('Why the final zero matters', 'Γιατί έχει σημασία το τελικό μηδέν'),
        p('For these exact constants, the quantum is the place value of the last written digit. Both numbers below equal one. The first is ten tenths, the second is one hundred hundredths.',
          'Γι’ αυτές τις ακριβείς σταθερές το κβάντο είναι η αξία της θέσης του τελευταίου ψηφίου. Και οι δύο αριθμοί ισούνται με τη μονάδα. Ο πρώτος είναι δέκα δέκατα και ο δεύτερος εκατό εκατοστά.') +
        block('κβάντο(δ64(1.0))  == δ64(0.1)\nκβάντο(δ64(1.00)) == δ64(0.01)') +
        p('The compiler can accept `1.0DD` even if the C library lacks `quantum`. This operation requires the decimal math facilities of `<tgmath.h>`. Converting `1.0` to a decimal type after compilation cannot reliably restore the written scale.',
          'Ο μεταγλωττιστής μπορεί να δέχεται το `1.0DD` ακόμη και αν η βιβλιοθήκη C δεν διαθέτει τη `quantum`. Η πράξη απαιτεί υποστήριξη δεκαδικών πράξεων στην `<tgmath.h>`. Η μετατροπή του `1.0` σε δεκαδικό τύπο εκ των υστέρων δεν ανακτά με αξιοπιστία την αρχική κλίμακα.') +
        '<p><a href="reference/tg-quantum.html#examples">'+t('See both checks in a complete program','Δες τους δύο ελέγχους σε πλήρες πρόγραμμα')+'</a></p>')
    return body
