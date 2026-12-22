"""Original bilingual introductory and operational chapters."""
from html import escape
import re


def guides_for(lang,block,pair,section,link,case_sink=None):
    t = lambda en,el: en if lang == 'en' else el

    def p(text):
        return '<p>'+re.sub(r'`([^`]+)`', r'<code>\1</code>', escape(text))+'</p>'

    def trace(caption, headings, rows):
        labels = ''.join(f'<th scope="col">{escape(h)}</th>' for h in headings)
        data = ''.join('<tr>'+''.join(f'<td>{escape(str(v))}</td>' for v in row)+'</tr>'
                       for row in rows)
        return (f'<table class="trace"><caption>{escape(caption)}</caption>'
                f'<thead><tr>{labels}</tr></thead><tbody>{data}</tbody></table>')

    def check(question, answer):
        return (p(question)+'<details class="variant"><summary>'+
                t('Check your answer','Έλεγξε την απάντησή σου')+'</summary>'+
                p(answer)+'</details>')

    lessons = []

    def lesson(sid, title, intro, c, el, output, refs, walkthrough=''):
        el = '#include <ellinika-c/ελληνικά.h>\n'+el
        if case_sink is not None:
            case_sink(sid, c, el, output)
        links = ', '.join(link('reference/'+slug+'.html', label) for slug,label in refs)
        body = (intro + pair(el,c,lang) +
                '<h3>'+t('Expected output','Αναμενόμενη έξοδος')+'</h3>'+
                '<pre class="output">'+escape(output)+'</pre>'+walkthrough+
                '<p>'+t('See also','Δείτε επίσης')+' · '+links+'</p>')
        lessons.append(section(sid, f'{len(lessons)+1}. {title}', body))

    lesson('first', t('Your first program','Το πρώτο πρόγραμμα'),
        p(t('The line `#include` asks the preprocessor to read a header before compilation. The Ελληνικά-C header supplies Greek spellings such as `κύρια`. The C version uses `<stdio.h>` for output. In either version, parentheses after a function name hold its parameters or the arguments supplied by a call.',
            'Η οδηγία `#include` ζητά από τον προεπεξεργαστή να διαβάσει μια κεφαλίδα πριν από τη μεταγλώττιση. Η κεφαλίδα του Ελληνικά-C παρέχει ελληνικές γραφές όπως `κύρια`. Η εκδοχή σε C χρησιμοποιεί την `<stdio.h>` για την έξοδο. Και στις δύο εκδοχές οι παρενθέσεις μετά το όνομα μιας συνάρτησης περιέχουν τις παραμέτρους της ή τα ορίσματα μιας κλήσης.')) +
        p(t('Execution starts in `main` (`κύρια`). Braces group statements into a block. The semicolon at the end of each statement here marks where it ends. Here `void` (`κενό`) means the function takes no arguments. Its result has type `int` (`ακέραιος`).',
            'Η εκτέλεση αρχίζει στη `main` (`κύρια`). Τα άγκιστρα ομαδοποιούν τις εντολές σε ένα μπλοκ. Το ελληνικό ερωτηματικό (`;`) εδώ δηλώνει το τέλος κάθε εντολής. Εδώ το `void` (`κενό`) δηλώνει ότι η συνάρτηση δεν δέχεται ορίσματα. Το αποτέλεσμά της έχει τύπο `int` (`ακέραιος`).')) +
        p(t('The header brings in the declaration of `printf` (`εμφάνισε`). The text in quotes ends with `\\n`, which starts a new line. The final `return 0` reports success to the system.',
            'Η κεφαλίδα παρέχει τη δήλωση της `printf` (`εμφάνισε`). Το κείμενο σε εισαγωγικά τελειώνει με `\\n`, που αλλάζει γραμμή. Η εντολή `επέστρεψε 0` δηλώνει στο σύστημα ότι το πρόγραμμα ολοκληρώθηκε επιτυχώς.')),
        r"""#include <stdio.h>
int main(void) {
    printf("Hello!\n");
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    εμφάνισε("Hello!\n");
    επέστρεψε 0;
}
""",
        'Hello!\n', [('printf','printf'), ('return','return')])

    lesson('values', t('Variables and expressions','Μεταβλητές και εκφράσεις'),
        p(t('The declaration creates two integer variables. The initial values are `6` for `a` and `7` for `b`. Between two numbers, `*` means multiplication. Evaluating `a * b` gives `42` and leaves both variables unchanged.',
            'Η δήλωση δημιουργεί δύο ακέραιες μεταβλητές. Η `a` παίρνει αρχική τιμή `6` και η `b` παίρνει `7`. Ανάμεσα σε δύο αριθμούς το `*` δηλώνει πολλαπλασιασμό. Η έκφραση `a * b` δίνει `42` και οι δύο μεταβλητές διατηρούν τις τιμές τους.')) +
        p(t('A declaration with an initial value is called an initialization. Later, `a = 9` assigns a new value to the same variable. If you declare a local variable like `int a` without initializing it, give it a value before reading it.',
            'Όταν δίνεις αρχική τιμή στη δήλωση μιας μεταβλητής, κάνεις αρχικοποίηση. Αργότερα η ανάθεση `a = 9` δίνει νέα τιμή στην ίδια μεταβλητή. Αν δηλώσεις τοπική μεταβλητή όπως `int a` χωρίς αρχικοποίηση, δώσε της τιμή πριν τη διαβάσεις.')) +
        p(t('Inside the format string, `%d` tells `printf` to print the next `int` in decimal. Outside a string, `%` between integers has a different meaning, which we will try shortly.',
            'Μέσα στη συμβολοσειρά μορφοποίησης, το `%d` λέει στην `εμφάνισε` να τυπώσει τον επόμενο ακέραιο σε δεκαδική μορφή. Έξω από τα εισαγωγικά, το `%` ανάμεσα σε ακεραίους έχει άλλη σημασία που θα δούμε σε λίγο.')),
        r"""#include <stdio.h>
int main(void) {
    int a = 6, b = 7;
    printf("%d\n", a * b);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    ακέραιος a = 6, b = 7;
    εμφάνισε("%d\n", a * b);
    επέστρεψε 0;
}
""",
        '42\n', [('int','int'), ('concept-object',t('object','αντικείμενο')), ('concept-initialization',t('initialization','αρχικοποίηση'))])

    lesson('updates', t('Increment and decrement','Αύξηση και μείωση κατά ένα'),
        p(t('Start with `i = 4`. The assignment `i = i + 1` reads the current value, adds one and stores the result in `i`. For this counter, `i += 1` and `++i` do the same job. To subtract one, use `i -= 1` or `--i`.',
            'Ξεκίνα με `i = 4`. Η ανάθεση `i = i + 1` διαβάζει την τρέχουσα τιμή, προσθέτει ένα και αποθηκεύει το αποτέλεσμα στην `i`. Για αυτόν τον μετρητή, οι εντολές `i += 1` και `++i` κάνουν το ίδιο. Για να αφαιρέσεις ένα, γράψε `i -= 1` ή `--i`.')) +
        p(t('Which value does `x` get? A prefix operator (`++i`, `--i`) gives the updated value. A postfix operator (`i++`, `i--`) gives the old value. In both cases the update is complete by the next statement. Each line of output shows `x` first and `i` second.',
            'Ποια τιμή παίρνει η `x`; Όταν ο τελεστής προηγείται (`++i`, `--i`), η έκφραση δίνει τη νέα τιμή. Όταν ακολουθεί (`i++`, `i--`), δίνει την παλιά. Και στις δύο περιπτώσεις η `i` έχει αλλάξει μέχρι την επόμενη εντολή. Κάθε γραμμή δείχνει πρώτα την `x` και μετά την `i`.')),
        """#include <stdio.h>
int main(void) {
    int i = 4;
    int x = i++;
    printf("%d %d\\n", x, i);
    x = ++i;
    printf("%d %d\\n", x, i);
    x = i--;
    printf("%d %d\\n", x, i);
    x = --i;
    printf("%d %d\\n", x, i);
    return 0;
}
""",
        """ακέραιος κύρια(κενό) {
    ακέραιος i = 4;
    ακέραιος x = i++;
    εμφάνισε("%d %d\\n", x, i);
    x = ++i;
    εμφάνισε("%d %d\\n", x, i);
    x = i--;
    εμφάνισε("%d %d\\n", x, i);
    x = --i;
    εμφάνισε("%d %d\\n", x, i);
    επέστρεψε 0;
}
""",
        '4 5\n6 6\n6 5\n4 4\n', [('int','int'),('concept-sequencing',t('sequencing','σειρά αξιολόγησης'))],
        trace(t('Follow the same counter through all four statements','Παρακολούθησε τον ίδιο μετρητή και στις τέσσερις εντολές'),
              (t('Update','Πράξη'),t('i before','i πριν'),'x',t('i after','i μετά')),
              [('i++',4,4,5),('++i',5,6,6),('i--',6,6,5),('--i',5,4,4)]) +
        p(t('Keep each update separate from the print call. In C17, reading and modifying `i` in separate arguments of the same call, as in `printf("%d %d", i++, i)`, has undefined behavior. Also keep signed counters within their type’s range.',
            'Κράτησε κάθε αλλαγή σε ξεχωριστή εντολή πριν από την εκτύπωση. Στη C17, αν διαβάσεις και αλλάξεις την `i` σε διαφορετικά ορίσματα της ίδιας κλήσης, όπως στην `printf("%d %d", i++, i)`, η συμπεριφορά είναι απροσδιόριστη. Φρόντισε επίσης ο προσημασμένος μετρητής να μένει στα όρια του τύπου του.')) +
        check(t('Replace only the first `i++` with `++i`. Which lines change?',
                'Αντικατάστησε μόνο το πρώτο `i++` με `++i`. Ποιες γραμμές αλλάζουν;'),
              t('Only the first line changes to `5 5`. The next statement still starts with `i` equal to 5.',
                'Μόνο η πρώτη γραμμή αλλάζει και γίνεται `5 5`. Η επόμενη εντολή ξεκινά πάλι με την `i` ίση με 5.')))

    lesson('remainder', t('Integer division and remainder','Ακέραια διαίρεση και υπόλοιπο'),
        p(t('Share seven apples equally between two people. Each gets three apples and one is left over. For integer operands, `7 / 2` gives the quotient `3` and `7 % 2` gives the remainder `1`. Check the result with `7 = 2 × 3 + 1`.',
            'Μοίρασε επτά μήλα εξίσου σε δύο άτομα. Ο καθένας παίρνει τρία και περισσεύει ένα. Με ακέραιους τελεστέους, το `7 / 2` δίνει το πηλίκο `3` και το `7 % 2` δίνει το υπόλοιπο `1`. Η επαλήθευση είναι `7 = 2 × 3 + 1`.')) +
        p(t('The operator `%` is often called modulus. C divides integers by truncating toward zero. A nonzero remainder has the sign of the dividend, so `-7 / 2` gives `-3` and `-7 % 2` gives `-1`. Both operations require a nonzero divisor and a representable quotient.',
            'Ο τελεστής `%` συχνά ονομάζεται modulo. Η C αποκόπτει το κλασματικό μέρος του πηλίκου προς το μηδέν. Το μη μηδενικό υπόλοιπο έχει το πρόσημο του διαιρετέου, οπότε το `-7 / 2` δίνει `-3` και το `-7 % 2` δίνει `-1`. Και για τις δύο πράξεις ο διαιρέτης πρέπει να είναι διάφορος του μηδενός και το πηλίκο να χωρά στον τύπο του αποτελέσματος.')),
        """#include <stdio.h>
int main(void) {
    printf("%d %d\\n", 7 / 2, 7 % 2);
    printf("%d %d\\n", 8 / 2, 8 % 2);
    printf("%d %d\\n", -7 / 2, -7 % 2);
    return 0;
}
""",
        """ακέραιος κύρια(κενό) {
    εμφάνισε("%d %d\\n", 7 / 2, 7 % 2);
    εμφάνισε("%d %d\\n", 8 / 2, 8 % 2);
    εμφάνισε("%d %d\\n", -7 / 2, -7 % 2);
    επέστρεψε 0;
}
""",
        '3 1\n4 0\n-3 -1\n', [('div','div'),('int','int')],
        p(t('A single `=` assigns a value. The comparison `==` asks whether two values are equal. The test `i % 2 == 0` is true for even integers. For odd integers use `i % 2 != 0`, which means the remainder differs from zero.',
            'Το μονό `=` αναθέτει μια τιμή. Το διπλό `==` ελέγχει αν δύο τιμές είναι ίσες. Η συνθήκη `i % 2 == 0` είναι αληθής για τους άρτιους ακεραίους. Για τους περιττούς γράψε `i % 2 != 0`, δηλαδή το υπόλοιπο διαφέρει από το μηδέν.')) +
        check(t('Why would `i % 2 == 1` miss some odd numbers?', 'Γιατί ο έλεγχος `i % 2 == 1` χάνει κάποιους περιττούς αριθμούς;'),
              t('For `-7` the remainder is `-1`. Comparing it with `1` fails.', 'Για το `-7` το υπόλοιπο είναι `-1`. Η σύγκριση με το `1` αποτυγχάνει.')))

    lesson('division', t('When division loses the fraction','Πότε χάνεται το κλασματικό μέρος'),
        p(t('The operand types determine how division works. In `double a = 7 / 2`, both operands are integers, so the division gives 3 before that result is converted to the floating-point value 3.0. Assigning to a `double` cannot recover the lost half.',
            'Οι τύποι των τελεστέων καθορίζουν πώς γίνεται η διαίρεση. Στο `double a = 7 / 2` οι δύο τελεστέοι είναι ακέραιοι, οπότε η διαίρεση δίνει 3 πριν μετατραπεί το αποτέλεσμα στην τιμή κινητής υποδιαστολής 3.0. Η αποθήκευση σε `double` δεν επαναφέρει το μισό που χάθηκε.')) +
        p(t('Writing `7.0` supplies a `double`. C converts the other operand for floating-point division. With a variable, the cast `(double)n` converts its value for this calculation and leaves `n` itself unchanged. Each `%.1f` prints a `double` with one digit after the decimal point.',
            'Το `7.0` έχει τύπο `double`. Η C μετατρέπει και τον άλλο τελεστέο για να γίνει διαίρεση κινητής υποδιαστολής. Για μια μεταβλητή, η ρητή μετατροπή `(double)n` αλλάζει την τιμή που χρησιμοποιείται στον υπολογισμό χωρίς να αλλάξει η ίδια η `n`. Κάθε `%.1f` τυπώνει έναν `double` με ένα δεκαδικό ψηφίο.')),
        r"""#include <stdio.h>
int main(void) {
    int n = 7;
    double a = 7 / 2;
    double b = 7.0 / 2;
    double c = (double)n / 2;
    printf("%.1f %.1f %.1f\n", a, b, c);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    ακέραιος n = 7;
    διπλός a = 7 / 2;
    διπλός b = 7.0 / 2;
    διπλός c = (διπλός)n / 2;
    εμφάνισε("%.1f %.1f %.1f\n", a, b, c);
    επέστρεψε 0;
}
""",
        '3.0 3.5 3.5\n', [('double','double'),('concept-conversion',t('conversions','μετατροπές'))],
        check(t('What changes if you cast the entire expression with `(double)(n / 2)`?',
                'Τι αλλάζει αν μετατρέψεις ολόκληρη την έκφραση γράφοντας `(double)(n / 2)`;'),
              t('The last value becomes `3.0`. The parentheses make the integer division happen first.',
                'Η τελευταία τιμή γίνεται `3.0`. Με τις παρενθέσεις γίνεται πρώτα η ακέραια διαίρεση.')))

    lesson('conditions', t('Conditions and a countdown','Συνθήκες και αντίστροφη μέτρηση'),
        p(t('In a condition, zero means false and any nonzero value means true. Comparisons produce 1 or 0. Read `<` as “less than”, `>` as “greater than” and `<=` or `>=` as including equality.',
            'Σε μια συνθήκη, το μηδέν σημαίνει ψευδές και κάθε άλλη αριθμητική τιμή σημαίνει αληθές. Οι συγκρίσεις δίνουν 1 ή 0. Το `<` σημαίνει «μικρότερο από», το `>` σημαίνει «μεγαλύτερο από» και τα `<=` και `>=` περιλαμβάνουν και την ισότητα.')) +
        p(t('A `while` loop checks its condition before every pass. Within the braces, `if` chooses the first branch when its condition holds and `else` handles the other case. The statement `--i` runs after either branch, so the counter eventually reaches zero.',
            'Ο βρόχος `όσο` (`while`) ελέγχει τη συνθήκη πριν από κάθε επανάληψη. Μέσα στα άγκιστρα, η `αν` (`if`) επιλέγει τον πρώτο κλάδο όταν ισχύει η συνθήκη της. Η `αλλιώς` (`else`) καλύπτει την άλλη περίπτωση. Η `--i` εκτελείται μετά από οποιονδήποτε κλάδο, οπότε ο μετρητής τελικά φτάνει στο μηδέν.')),
        """#include <stdio.h>
int main(void) {
    int i = 3;
    while (i > 0) {
        if (i == 1) {
            printf("Go!\\n");
        } else {
            printf("%d\\n", i);
        }
        --i;
    }
    return 0;
}
""",
        """ακέραιος κύρια(κενό) {
    ακέραιος i = 3;
    όσο (i > 0) {
        αν (i == 1) {
            εμφάνισε("Go!\\n");
        } αλλιώς {
            εμφάνισε("%d\\n", i);
        }
        --i;
    }
    επέστρεψε 0;
}
""",
        '3\n2\nGo!\n', [('while','while'),('if','if'),('else','else')],
        check(t('What happens if the counter starts at zero?', 'Τι γίνεται αν ο μετρητής ξεκινήσει από το μηδέν;'),
              t('The first test fails. The entire body is skipped and nothing is printed.',
                'Ο πρώτος έλεγχος δίνει ψευδές. Το σώμα παραλείπεται εντελώς και δεν τυπώνεται τίποτα.')))

    lesson('flow', t('Selection and iteration','Επιλογή και επανάληψη'),
        p(t('Read the three parts of `for` (`για`) from left to right. Set `i` to zero once. Before each pass, check `i < 5`. After the body, `++i` increases the counter by one. Here `i++` would also work because the loop discards the value of the update expression.',
            'Διάβασε τα τρία μέρη της `για` (`for`) από αριστερά προς τα δεξιά. Δώσε μία φορά στην `i` την τιμή μηδέν. Πριν από κάθε επανάληψη έλεγξε αν `i < 5`. Μετά το σώμα, η `++i` αυξάνει τον μετρητή κατά ένα. Εδώ θα λειτουργούσε και η `i++`, επειδή ο βρόχος δεν χρησιμοποιεί την τιμή της έκφρασης αύξησης.')) +
        p(t('The two semicolons in the loop header separate initialization, test and update. The counter declared there is local to the loop. Inside its body, `%` binds more tightly than `==`, so read the test as `(i % 2) == 0`.',
            'Τα δύο ελληνικά ερωτηματικά στην κεφαλή του βρόχου χωρίζουν την αρχικοποίηση, τον έλεγχο και την ενημέρωση. Ο μετρητής που δηλώνεται εκεί είναι τοπικός στον βρόχο. Στο σώμα του, το `%` έχει μεγαλύτερη προτεραιότητα από το `==`, οπότε διάβασε τη συνθήκη ως `(i % 2) == 0`.')) +
        p(t('The `if` (`αν`) runs the addition only when `i % 2 == 0`. For these variables, `sum += i` means `sum = sum + i`. The counter advances even when the addition is skipped.',
            'Η `αν` (`if`) εκτελεί την πρόσθεση μόνο όταν ισχύει `i % 2 == 0`. Για αυτές τις μεταβλητές, το `sum += i` σημαίνει `sum = sum + i`. Ο μετρητής προχωρά ακόμη και όταν παραλείπεται η πρόσθεση.')),
        r"""#include <stdio.h>
int main(void) {
    int sum = 0;
    for (int i = 0; i < 5; ++i) {
        if (i % 2 == 0) {
            sum += i;
        }
    }
    printf("%d\n", sum);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    ακέραιος sum = 0;
    για (ακέραιος i = 0; i < 5; ++i) {
        αν (i % 2 == 0) {
            sum += i;
        }
    }
    εμφάνισε("%d\n", sum);
    επέστρεψε 0;
}
""",
        '6\n', [('for','for'), ('if','if'), ('while','while')],
        trace(t('The running sum starts at zero','Το άθροισμα ξεκινά από το μηδέν'),
              ('i','i % 2',t('Add i?', 'Πρόσθεση;'),'sum'),
              [(0,0,t('Yes','Ναι'),0),(1,1,t('No','Όχι'),0),(2,0,t('Yes','Ναι'),2),
               (3,1,t('No','Όχι'),2),(4,0,t('Yes','Ναι'),6)]) +
        p(t('At `i = 5`, the test `5 < 5` fails. The sum is `0 + 2 + 4 = 6`.',
            'Όταν η `i` φτάνει το 5, η συνθήκη `5 < 5` είναι ψευδής. Το άθροισμα είναι `0 + 2 + 4 = 6`.')) +
        check(t('Change `==` to `!=`. What will the program print?', 'Άλλαξε το `==` σε `!=`. Τι θα τυπώσει το πρόγραμμα;'),
              t('It adds the odd numbers 1 and 3, so it prints `4`.',
                'Τώρα προσθέτει τους περιττούς αριθμούς. Το άθροισμα είναι `1 + 3 = 4`, άρα τυπώνει `4`.')))
    lesson('by-value', t('Functions and copies','Συναρτήσεις και αντίγραφα'),
        p(t('A function groups instructions under a name. Read `static int next(int x)` from the outside in. At file scope, `static` keeps the name local to this translation unit. The first `int` gives the return type. The parameter `x` is an integer local to this call.',
            'Μια συνάρτηση ομαδοποιεί εντολές κάτω από ένα όνομα. Στον ορισμό `static int next(int x)`, το `static` (`στατικός`) περιορίζει το όνομα σε αυτή τη μονάδα μεταγλώττισης. Το πρώτο `int` δίνει τον τύπο επιστροφής. Η παράμετρος `x` είναι ένας ακέραιος τοπικός στη συγκεκριμένη κλήση.')) +
        p(t('In `next(n)`, the argument `n` supplies the value 41. C passes arguments by value, so `x` starts with a copy. Increasing `x` changes the copy. The statement `return x` sends the new value back to the caller, which stores it in `result`.',
            'Στην κλήση `next(n)`, το όρισμα `n` δίνει την τιμή 41. Η C περνά τα ορίσματα κατά τιμή, άρα η `x` ξεκινά με ένα αντίγραφο. Η αύξηση της `x` αλλάζει το αντίγραφο. Η `επέστρεψε x` στέλνει τη νέα τιμή πίσω στη συνάρτηση που έκανε την κλήση και εκεί αποθηκεύεται στη `result`.')),
        """#include <stdio.h>
static int next(int x) {
    ++x;
    return x;
}
int main(void) {
    int n = 41;
    int result = next(n);
    printf("%d %d\\n", n, result);
    return 0;
}
""",
        """στατικός ακέραιος next(ακέραιος x) {
    ++x;
    επέστρεψε x;
}
ακέραιος κύρια(κενό) {
    ακέραιος n = 41;
    ακέραιος result = next(n);
    εμφάνισε("%d %d\\n", n, result);
    επέστρεψε 0;
}
""",
        '41 42\n', [('return','return'),('static','static'),('concept-scope',t('scope','εμβέλεια'))],
        p(t('When the function returns, its local `x` ceases to exist. The variables `n` and `result` still belong to `main`. To store the returned value back in `n`, the caller could write `n = next(n)`.',
            'Με την επιστροφή της συνάρτησης η τοπική `x` παύει να υπάρχει. Οι μεταβλητές `n` και `result` εξακολουθούν να ανήκουν στην `κύρια`. Για να αποθηκεύσει το αποτέλεσμα στην ίδια την `n`, η `κύρια` θα μπορούσε να γράψει `n = next(n)`.')))

    lesson('pointers', t('Addresses and pointers','Διευθύνσεις και δείκτες'),
        p(t('The variable `n` stores the number 41. The expression `&n` gives its address in memory. A pointer variable can hold an address. The declaration `int *p = &n` creates a pointer to an integer and makes it point to `n`.',
            'Η μεταβλητή `n` αποθηκεύει τον αριθμό 41. Η έκφραση `&n` δίνει τη διεύθυνσή της στη μνήμη. Μια μεταβλητή δείκτη μπορεί να κρατά μια διεύθυνση. Η δήλωση `int *p = &n` δημιουργεί έναν δείκτη προς ακέραιο και τον κάνει να δείχνει στην `n`.')) +
        p(t('In a declaration, `*` marks a pointer. In an expression, `*p` means “the object at the address in p”. This is called dereferencing. Reading `*p` reads `n`. Assigning to `*p` writes to `n`. Compare that with `int copy = n`, which creates a separate integer.',
            'Σε μια δήλωση, το `*` δηλώνει δείκτη. Σε μια έκφραση, το `*p` σημαίνει «το αντικείμενο στη διεύθυνση που κρατά ο p». Η πράξη λέγεται αποαναφορά. Όταν διαβάζεις το `*p`, διαβάζεις την `n`. Όταν γράφεις στο `*p`, αλλάζεις την `n`. Σύγκρινέ το με το `int copy = n`, που δημιουργεί έναν ξεχωριστό ακέραιο.')),
        """#include <stdio.h>
int main(void) {
    int n = 41;
    int copy = n;
    int *p = &n;
    *p = 42;
    printf("%d %d %d\\n", n, copy, *p);
    p = &copy;
    *p = 7;
    printf("%d %d %d\\n", n, copy, *p);
    return 0;
}
""",
        """ακέραιος κύρια(κενό) {
    ακέραιος n = 41;
    ακέραιος copy = n;
    ακέραιος *p = &n;
    *p = 42;
    εμφάνισε("%d %d %d\\n", n, copy, *p);
    p = &copy;
    *p = 7;
    εμφάνισε("%d %d %d\\n", n, copy, *p);
    επέστρεψε 0;
}
""",
        '42 41 42\n42 7 7\n', [('concept-pointer',t('pointer','δείκτης')),('concept-lifetime',t('lifetime','διάρκεια ζωής'))],
        trace(t('Which integer does p point to?', 'Σε ποιον ακέραιο δείχνει ο p;'),
              ('p','n','copy','*p'),[('&n',41,41,41),('&n',42,41,42),('&copy',42,41,41),('&copy',42,7,7)]) +
        p(t('The assignment `p = &copy` changes the address in `p`. Neither integer changes until `*p = 7`. Only dereference a pointer that points to a live, accessible object. A null pointer points to no object. A pointer to a local variable becomes unusable when that variable’s lifetime ends.',
            'Η ανάθεση `p = &copy` αλλάζει τη διεύθυνση που κρατά ο `p`. Οι δύο ακέραιοι διατηρούν τις τιμές τους μέχρι την εντολή `*p = 7`. Κάνε αποαναφορά μόνο όταν ο δείκτης δείχνει σε υπαρκτό, προσβάσιμο αντικείμενο. Ο μηδενικός δείκτης δεν δείχνει σε κανένα αντικείμενο. Όταν λήξει η διάρκεια ζωής μιας τοπικής μεταβλητής, ο δείκτης προς αυτήν δεν μπορεί πλέον να χρησιμοποιηθεί.')) +
        check(t('Remove the line `p = &copy`. What does the second call print?', 'Αφαίρεσε τη γραμμή `p = &copy`. Τι τυπώνει η δεύτερη κλήση;'),
              t('It prints `7 41 7`. The pointer still points to `n`.', 'Τυπώνει `7 41 7`. Ο δείκτης συνεχίζει να δείχνει στην `n`.')))

    lesson('functions', t('Changing a caller’s variable','Αλλαγή μεταβλητής μέσω δείκτη'),
        p(t('You may hear this called “passing by reference”. C has no separate reference type like C++. The call `increment(&n)` passes a copy of the address. Both the caller and the function can now reach the same integer. The return type `void` means the function returns no value.',
            'Ίσως ακούσεις τον όρο «πέρασμα με αναφορά». Η C δεν διαθέτει ξεχωριστό τύπο αναφοράς όπως η C++. Η κλήση `increment(&n)` μεταβιβάζει αντίγραφο της διεύθυνσης. Έτσι και οι δύο συναρτήσεις έχουν πρόσβαση στον ίδιο ακέραιο. Ο τύπος επιστροφής `void` (`κενό`) σημαίνει ότι η συνάρτηση δεν επιστρέφει τιμή.')) +
        p(t('Read `++(*p)` from the parentheses outward. First `*p` identifies `n`. Then `++` adds one to that integer. Here it does the same work as `*p = *p + 1`.',
            'Διάβασε το `++(*p)` ξεκινώντας από την παρένθεση. Πρώτα το `*p` προσδιορίζει την `n`. Έπειτα το `++` προσθέτει ένα σε αυτόν τον ακέραιο. Εδώ κάνει την ίδια δουλειά με το `*p = *p + 1`.')),
        r"""#include <stdio.h>
static void increment(int *p) {
    ++(*p);
}
int main(void) {
    int n = 41;
    increment(&n);
    printf("%d\n", n);
    return 0;
}
""",
        r"""στατικός κενό increment(ακέραιος *p) {
    ++(*p);
}
ακέραιος κύρια(κενό) {
    ακέραιος n = 41;
    increment(&n);
    εμφάνισε("%d\n", n);
    επέστρεψε 0;
}
""",
        '42\n', [('concept-pointer',t('pointer','δείκτης')), ('concept-lifetime',t('lifetime','διάρκεια ζωής'))],
        p(t('The shorter spelling `++*p` also means `++(*p)`. Be careful with `*p++`. It groups as `*(p++)` and advances the pointer, leaving the integer unchanged. To increment the integer and use its old value, write `(*p)++`.',
            'Η συντομότερη γραφή `++*p` σημαίνει επίσης `++(*p)`. Πρόσεξε το `*p++`. Διαβάζεται ως `*(p++)` και προχωρά τον δείκτη αφήνοντας τον ακέραιο αμετάβλητο. Για να αυξήσεις τον ακέραιο και να χρησιμοποιήσεις την παλιά τιμή του, γράψε `(*p)++`.')))

    lesson('arrays', t('Arrays and bounds','Πίνακες και όρια'),
        p(t('The braces supply three consecutive integers. The compiler counts them because the brackets in `a[]` are empty. Counting positions from zero gives `a[0]` = 2, `a[1]` = 4 and `a[2]` = 6. Accessing `a[3]` goes past the end and has undefined behavior.',
            'Τα άγκιστρα δίνουν τρεις διαδοχικούς ακεραίους. Επειδή οι αγκύλες στο `a[]` είναι κενές, ο μεταγλωττιστής μετρά τα στοιχεία. Οι θέσεις ξεκινούν από το μηδέν, άρα `a[0]` = 2, `a[1]` = 4 και `a[2]` = 6. Η πρόσβαση στο `a[3]` ξεπερνά τα όρια και έχει απροσδιόριστη συμπεριφορά.')) +
        p(t('The operator `sizeof` (`μέγεθος`) measures bytes. Divide the byte size of the whole array by that of one element to get the count. The result has unsigned type `size_t`, printed with `%zu`. The element itself has type `int`, printed with `%d`.',
            'Ο τελεστής `sizeof` (`μέγεθος`) μετρά byte. Διαίρεσε το μέγεθος ολόκληρου του πίνακα με το μέγεθος ενός στοιχείου για να βρεις το πλήθος τους. Το αποτέλεσμα έχει απρόσημο τύπο `size_t` και τυπώνεται με `%zu`. Το ίδιο το στοιχείο έχει τύπο `int` και τυπώνεται με `%d`.')),
        r"""#include <stdio.h>
int main(void) {
    int a[] = {2, 4, 6};
    printf("%zu %d\n", sizeof a / sizeof a[0], a[2]);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    ακέραιος a[] = {2, 4, 6};
    εμφάνισε("%zu %d\n", μέγεθος a / μέγεθος a[0], a[2]);
    επέστρεψε 0;
}
""",
        '3 6\n', [('concept-array',t('array','πίνακας')), ('sizeof','sizeof'), ('concept-ub',t('undefined behavior','απροσδιόριστη συμπεριφορά'))],
        check(t('If an integer occupies four bytes here, what does `sizeof a` give?', 'Αν ένας ακέραιος καταλαμβάνει εδώ τέσσερα byte, τι δίνει το `sizeof a`;'),
              t('It gives 12 bytes. Dividing by 4 gives 3 elements. The count stays 3 on systems with a different integer size.',
                'Δίνει 12 byte. Η διαίρεση με το 4 δίνει 3 στοιχεία. Το πλήθος παραμένει 3 και σε συστήματα με διαφορετικό μέγεθος ακεραίου.')))

    lesson('array-parameters', t('Passing an array and its length','Πέρασμα πίνακα και πλήθους στοιχείων'),
        p(t('In the call `total(a, count)`, the array expression converts to a pointer to its first element, `&a[0]`. The pointer carries no length. Compute the count in `main`, where `a` is still an array, and pass it separately.',
            'Στην κλήση `total(a, count)`, η έκφραση `a` μετατρέπεται σε δείκτη προς το πρώτο στοιχείο, δηλαδή `&a[0]`. Ο δείκτης δεν περιέχει το πλήθος των στοιχείων. Υπολόγισέ το στην `κύρια`, όπου η `a` είναι πίνακας, και πέρασέ το χωριστά.')) +
        p(t('Inside `total`, `const int *p` allows reading integers but prevents modifying them through `p`. The expression `p + i` moves by `i` elements. Reading `p[i]` means reading `*(p + i)`. Keep `i < count` and supply a count within the actual array bounds.',
            'Μέσα στην `total`, η δήλωση `const int *p` επιτρέπει ανάγνωση των ακεραίων αλλά εμποδίζει την τροποποίησή τους μέσω του `p`. Η έκφραση `p + i` δίνει διεύθυνση κατά `i` στοιχεία πιο πέρα. Το `p[i]` ισοδυναμεί με `*(p + i)`. Διατήρησε τη συνθήκη `i < count` και δώσε πλήθος που δεν υπερβαίνει τα πραγματικά όρια του πίνακα.')),
        """#include <stdio.h>
static int total(const int *p, size_t count) {
    int sum = 0;
    for (size_t i = 0; i < count; ++i) {
        sum += p[i];
    }
    return sum;
}
int main(void) {
    int a[] = {2, 4, 6};
    size_t count = sizeof a / sizeof a[0];
    printf("%d\\n", total(a, count));
    return 0;
}
""",
        """στατικός ακέραιος total(σταθερός ακέραιος *p, τύπος_μεγέθους count) {
    ακέραιος sum = 0;
    για (τύπος_μεγέθους i = 0; i < count; ++i) {
        sum += p[i];
    }
    επέστρεψε sum;
}
ακέραιος κύρια(κενό) {
    ακέραιος a[] = {2, 4, 6};
    τύπος_μεγέθους count = μέγεθος a / μέγεθος a[0];
    εμφάνισε("%d\\n", total(a, count));
    επέστρεψε 0;
}
""",
        '12\n', [('const','const'),('size-t','size_t'),('sizeof','sizeof')],
        p(t('The sum grows from 0 to 2, then 6, then 12. Inside the function, `sizeof p` measures the pointer itself. Even writing the parameter as `const int p[]` makes it a pointer parameter.',
            'Το άθροισμα από 0 γίνεται 2, μετά 6 και τέλος 12. Μέσα στη συνάρτηση, το `sizeof p` μετρά το μέγεθος του ίδιου του δείκτη. Ακόμη κι αν δηλώσεις την παράμετρο ως `const int p[]`, η συνάρτηση δέχεται δείκτη.')))

    lesson('memory', t('Allocating and releasing memory','Δέσμευση και αποδέσμευση μνήμης'),
        p(t('Use `malloc` to request storage whose lifetime you control. Here `sizeof *p` asks how many bytes one `int` needs. With this fixed type, `sizeof` does not evaluate `*p`, so the pointer need not hold an address yet.',
            'Με τη `malloc` (`δέσμευσε`) ζητάς χώρο του οποίου ελέγχεις τη διάρκεια ζωής. Εδώ το `sizeof *p` ζητά το πλήθος των byte που χρειάζεται ένας `int`. Με αυτόν τον τύπο σταθερού μεγέθους το `sizeof` δεν αποτιμά την έκφραση `*p`, οπότε ο δείκτης δεν χρειάζεται ακόμη να έχει διεύθυνση.')) +
        p(t('On failure `malloc` returns the null pointer `NULL`. The operator `!` reverses a truth test. For a pointer, `if (!p)` means `if (p == NULL)`. Without braces the condition controls only the next statement. Here that statement exits with status 1 before any access through `p`.',
            'Σε αποτυχία η `malloc` επιστρέφει μηδενικό δείκτη (`NULL`, δηλαδή `ουδέν`). Το `!` αντιστρέφει το αποτέλεσμα ενός λογικού ελέγχου. Για δείκτη, το `αν (!p)` ισοδυναμεί με `αν (p == ουδέν)`. Χωρίς άγκιστρα η συνθήκη ελέγχει μόνο την επόμενη εντολή. Εδώ αυτή η εντολή τερματίζει το πρόγραμμα με κωδικό 1 πριν από οποιαδήποτε πρόσβαση μέσω του `p`.')),
        r"""#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int *p = malloc(sizeof *p);
    if (!p) return 1;
    *p = 42;
    printf("%d\n", *p);
    free(p);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    ακέραιος *p = δέσμευσε(μέγεθος *p);
    αν (!p) επέστρεψε 1;
    *p = 42;
    εμφάνισε("%d\n", *p);
    αποδέσμευσε(p);
    επέστρεψε 0;
}
""",
        '42\n', [('malloc','malloc'), ('free','free'), ('logical-not','!')],
        p(t('The output assumes allocation succeeds. The memory initially has no usable integer value, so store 42 before reading. Release this block once with `free(p)`. Do not read through the pointer or free the same block again. Local variables such as the earlier `n` need no `free`.',
            'Η έξοδος προϋποθέτει επιτυχή δέσμευση. Η μνήμη δεν έχει ακόμη αρχικοποιηθεί, οπότε γράψε 42 πριν διαβάσεις. Αποδέσμευσε τον χώρο μία φορά με `αποδέσμευσε(p)`. Μην ξαναδιαβάσεις μέσω του δείκτη και μην αποδεσμεύσεις δεύτερη φορά τον ίδιο χώρο. Οι τοπικές μεταβλητές όπως η προηγούμενη `n` δεν χρειάζονται `free`.')))

    lesson('strings', t('Characters, strings and bytes','Χαρακτήρες, συμβολοσειρές και byte'),
        p(t('Single quotes in `\'a\'` denote a character constant. Double quotes in `"abc"` produce a string. The array `s` holds four bytes here, including a final zero byte written `\'\\0\'`. The digit `\'0\'` is a different character.',
            'Τα μονά εισαγωγικά στο `\'a\'` δηλώνουν σταθερά χαρακτήρα. Τα διπλά εισαγωγικά στο `"abc"` σχηματίζουν συμβολοσειρά. Εδώ ο πίνακας `s` έχει τέσσερα byte, μαζί με το τελικό μηδενικό byte που γράφεται `\'\\0\'`. Το ψηφίο `\'0\'` είναι διαφορετικός χαρακτήρας.')) +
        p(t('The function `strlen` counts bytes up to the first zero byte and excludes it. The operator `sizeof` counts every byte of this array. In UTF-8, a Greek letter may occupy several bytes, so a byte count may differ from a letter count.',
            'Η `strlen` (`μήκος_κειμένου`) μετρά τα byte πριν από το πρώτο μηδενικό byte. Ο τελεστής `sizeof` μετρά όλα τα byte του συγκεκριμένου πίνακα. Στην κωδικοποίηση UTF-8 ένα ελληνικό γράμμα μπορεί να καταλαμβάνει περισσότερα από ένα byte, οπότε το πλήθος των byte μπορεί να διαφέρει από το πλήθος των γραμμάτων.')),
        r"""#include <stdio.h>
#include <string.h>
int main(void) {
    char s[] = "abc";
    printf("%zu %zu\n", strlen(s), sizeof s);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    χαρακτήρας s[] = "abc";
    εμφάνισε("%zu %zu\n", μήκος_κειμένου(s), μέγεθος s);
    επέστρεψε 0;
}
""",
        '3 4\n', [('strlen','strlen'), ('memcpy','memcpy'), ('concept-array',t('array','πίνακας'))],
        check(t('Insert `s[1] = \'\\0\';` before printing. What changes?', 'Πρόσθεσε την εντολή `s[1] = \'\\0\';` πριν από την εκτύπωση. Τι αλλάζει;'),
              t('The output becomes `1 4`. Only the first letter precedes the new terminator. The array still has four bytes.',
                'Η έξοδος γίνεται `1 4`. Μόνο το πρώτο γράμμα προηγείται του νέου τερματιστή. Ο πίνακας εξακολουθεί να έχει τέσσερα byte.')))

    lesson('structures', t('Structures, dots and arrows','Δομές, τελείες και βέλη'),
        p(t('The declaration `struct point` groups two named members, `x` and `y`. The initializer `{3, 4}` fills them in declaration order. Use the dot in `p.x` when you have the structure itself.',
            'Η δήλωση `struct point` ομαδοποιεί δύο μέλη με ονόματα `x` και `y`. Το `{3, 4}` δίνει τιμές με τη σειρά της δήλωσής τους. Χρησιμοποίησε την τελεία στο `p.x` όταν έχεις την ίδια τη δομή.')) +
        p(t('Here `q` points to `p`. The arrow in `q->y` selects a member through a pointer. It is shorthand for `(*q).y`. Both refer to the same member as `p.y`.',
            'Εδώ ο `q` δείχνει στην `p`. Το βέλος στο `q->y` επιλέγει μέλος μέσω δείκτη. Είναι σύντομη γραφή του `(*q).y`. Και οι δύο γραφές προσπελάζουν το ίδιο μέλος με το `p.y`.')),
        r"""#include <stdio.h>
struct point { int x; int y; };
int main(void) {
    struct point p = {3, 4};
    struct point *q = &p;
    q->y += 1;
    printf("%d %d\n", p.x, p.y);
    return 0;
}
""",
        r"""δομή point { ακέραιος x; ακέραιος y; };
ακέραιος κύρια(κενό) {
    δομή point p = {3, 4};
    δομή point *q = &p;
    q->y += 1;
    εμφάνισε("%d %d\n", p.x, p.y);
    επέστρεψε 0;
}
""",
        '3 5\n', [('struct','struct'), ('union','union'), ('concept-object',t('object','αντικείμενο'))],
        p(t('Adding 1 through `q` changes the second coordinate from 4 to 5. Printing `p.y` lets you see the change in the original structure.',
            'Προσθέτοντας 1 μέσω του `q`, αλλάζεις τη δεύτερη συντεταγμένη από 4 σε 5. Με την εκτύπωση του `p.y` βλέπεις την αλλαγή στην αρχική δομή.')))

    lesson('errors', t('Checking a number from text','Έλεγχος αριθμού από κείμενο'),
        p(t('The pointer `s` gives read-only access to the text. The function `strtol` (declared in `<stdlib.h>`) reads a `long` integer in base 10. Reset `errno` from `<errno.h>` before the call so an old error cannot be mistaken for a new one. Use `%ld` to print the resulting `long`.',
            'Ο δείκτης `s` επιτρέπει μόνο ανάγνωση του κειμένου μέσω αυτού. Η `strtol` (δηλωμένη στην `<stdlib.h>`) διαβάζει έναν ακέραιο τύπου `long` στο δεκαδικό σύστημα. Μηδένισε την `errno` της `<errno.h>` πριν από την κλήση για να μη θεωρήσεις ένα παλιό σφάλμα καινούργιο. Τύπωσε το αποτέλεσμα τύπου `long` με `%ld`.')) +
        p(t('The variable `end` is itself a pointer. Its address `&end` has type `char **`, a pointer to a pointer. Passing that address lets `strtol` store the position where it stopped. The expression `*end` then reads the character at that position.',
            'Η `end` είναι και η ίδια δείκτης. Η διεύθυνσή της `&end` έχει τύπο `char **`, δηλαδή δείκτης προς δείκτη. Περνώντας αυτή τη διεύθυνση επιτρέπεις στη `strtol` να αποθηκεύσει στην `end` τη θέση όπου σταμάτησε. Το `*end` διαβάζει έπειτα τον χαρακτήρα σε εκείνη τη θέση.')) +
        p(t('Logical OR (`||`) stops at the first true condition. We reject the input if no digits were read (`end == s`), if any text remains (`*end != \'\\0\'`), or if the value is out of range (`errno == ERANGE`). Logical AND (`&&`) would require all conditions to hold and would stop at the first false one.',
            'Το λογικό Ή (`||`) σταματά στην πρώτη αληθή συνθήκη. Απορρίπτουμε την είσοδο αν δεν διαβάστηκε κανένα ψηφίο (`end == s`), αν περίσσεψε κείμενο (`*end != \'\\0\'`) ή αν η τιμή είναι εκτός ορίων (`errno == ERANGE`). Το λογικό ΚΑΙ (`&&`) θα απαιτούσε να ισχύουν όλες οι συνθήκες και θα σταματούσε στην πρώτη ψευδή.')),
        r"""#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
int main(void) {
    const char *s = "42";
    char *end;
    errno = 0;
    long n = strtol(s, &end, 10);
    if (end == s || *end != '\0' || errno == ERANGE) return 1;
    printf("%ld\n", n);
    return 0;
}
""",
        r"""ακέραιος κύρια(κενό) {
    σταθερός χαρακτήρας *s = "42";
    χαρακτήρας *end;
    errno = 0;
    μακρύς n = κείμενο_σε_μακρύ(s, &end, 10);
    αν (end == s || *end != '\0' || errno == ERANGE) επέστρεψε 1;
    εμφάνισε("%ld\n", n);
    επέστρεψε 0;
}
""",
        '42\n', [('strtol','strtol'), ('logical-or','||'), ('logical-and','&&')],
        p(t('With `"42"`, the function consumes both digits. The pointer `end` reaches the final zero byte, and all three error checks are false. With `"0"`, conversion also succeeds. A return value of zero alone cannot tell you whether the conversion failed.',
            'Με το `"42"`, η συνάρτηση διαβάζει και τα δύο ψηφία. Ο δείκτης `end` φτάνει στο τελικό μηδενικό byte και οι τρεις έλεγχοι σφάλματος δίνουν ψευδές. Η μετατροπή πετυχαίνει και με το `"0"`. Η τιμή επιστροφής μηδέν από μόνη της δεν αρκεί για να διαπιστώσεις αποτυχία.')) +
        check(t('Try `"42x"` and then `"x42"`. Which check rejects each input?', 'Δοκίμασε το `"42x"` και μετά το `"x42"`. Ποιος έλεγχος απορρίπτει κάθε είσοδο;'),
              t('With `"42x"`, `*end` is `\'x\'`. With `"x42"`, `end == s` is true. Both runs return 1 and print nothing.',
                'Με το `"42x"`, το `*end` είναι `\'x\'`. Με το `"x42"`, ισχύει `end == s`. Και στις δύο περιπτώσεις το πρόγραμμα επιστρέφει 1 και δεν τυπώνει τίποτα.')))

    # This additional C23 program is built and translated by tests/shorthand.py.
    from pathlib import Path
    sample = (Path(__file__).resolve().parents[1]/'examples/shorthand.c').read_text(encoding='utf-8')
    type_sample = (Path(__file__).resolve().parents[1]/'examples/type-names.c').read_text(encoding='utf-8')
    types = section('type-names',t('Types and limits','Τύποι και όρια'),
        p(t('The spellings `ακ` and `εμφ` stand for `int` and `printf`. The two limits in this example are aliases for `WINT_MAX`. Both variables already hold that maximum, so the guard prevents an increment at the limit.',
            'Οι σύντομες γραφές `ακ` και `εμφ` αντιστοιχούν στα `int` και `printf`. Τα δύο ονόματα του ορίου αντιστοιχούν στο `WINT_MAX`. Και οι δύο μεταβλητές έχουν ήδη τη μέγιστη τιμή, οπότε ο έλεγχος εμποδίζει την αύξηση στο όριο.'))+
        p(t('Start with the type, then add a suffix for its limit. For example, εακ means wide integer (wint_t). The suffixes _μεγ, _ελ and _πλ mean maximum, minimum and width in bits. The width macros require C23.',
            'Ξεκίνα με τον τύπο και πρόσθεσε την κατάληξη για το όριο που χρειάζεσαι. Το εακ σημαίνει ευρύς ακέραιος (wint_t). Οι καταλήξεις _μεγ, _ελ και _πλ δηλώνουν μέγιστο, ελάχιστο και πλάτος σε bit. Οι μακροεντολές πλάτους απαιτούν C23.'))+
        p(t('For fixed widths, ακ32 is int32_t and αακ32 is its unsigned counterpart. The prefixes τ and γ select the least-width and fast families. Check that the host provides the type before using it.',
            'Για σταθερό πλάτος, ακ32 σημαίνει int32_t και αακ32 είναι ο αντίστοιχος απρόσημος τύπος. Το πρόθεμα τ δηλώνει τύπο με τουλάχιστον το ζητούμενο πλάτος και το γ τον αντίστοιχο γρήγορο τύπο. Έλεγξε αν ο τύπος παρέχεται στο σύστημά σου.'))+
        '<p>'+', '.join(link('reference/'+slug+'.html#examples',name) for slug,name in [
            ('int','int'),('char','char'),('float','float'),('double','double'),('uint32','uint32_t'),
            ('size-t','size_t'),('wint-t','wint_t'),('wint-max','WINT_MAX'),('wint-min','WINT_MIN'),
            ('wint-width','WINT_WIDTH')])+'</p>'+
        '<p>'+link('categories/types.html',t('Browse all type examples','Όλα τα παραδείγματα τύπων'))+'</p>'+
        '<h3>'+t('Mixing spellings in C17','Συνδυασμός γραφών στη C17')+'</h3>'+block(type_sample)+
        '<h3>'+t('Expected output','Αναμενόμενη έξοδος')+'</h3><pre class="output">3 1</pre>'+
        p(t('The integer sum is 3. Both names for the upper bound give the same value, so the increment is skipped and the comparison prints 1.',
            'Το άθροισμα των ακεραίων είναι 3. Οι δύο γραφές του ανώτατου ορίου δίνουν την ίδια τιμή, οπότε η αύξηση παραλείπεται και η σύγκριση εμφανίζει 1.')))
    guide = section('short-forms',t('Full and short names','Πλήρεις και σύντομες γραφές'),
        p(t('Write either spelling in the same file. Each expands directly to the same C name. Search accepts either spelling. In your code, preserve the accents, case and underscores.',
            'Στο ίδιο αρχείο μπορείς να χρησιμοποιήσεις και τις δύο γραφές. Ο προεπεξεργαστής τις αντικαθιστά με το ίδιο όνομα της C. Η αναζήτηση δέχεται και τις δύο. Στον κώδικα διατήρησε τους τόνους, τα πεζά και κεφαλαία γράμματα και τις κάτω παύλες.'))+
        p(t('For integer input, `διάβ_16_γ32` reads hexadecimal digits into a `uint_fast32_t`. For output, `εμφ_16_γ32` prints that type in hexadecimal.',
            'Για ανάγνωση ακεραίων η `διάβ_16_γ32` δίνει τη μορφή που διαβάζει δεκαεξαδικά ψηφία σε μεταβλητή τύπου `uint_fast32_t`. Για εκτύπωση του ίδιου τύπου σε δεκαεξαδική μορφή χρησιμοποίησε την `εμφ_16_γ32`.'))+
        '<p>'+link('reference/scnxfast32.html#examples',t('Read 2a and print 42','Διάβασε 2a και τύπωσε 42'))+
        ' · '+link('headers/inttypes.html#formats',t('Integer format guide','Οδηγός μορφοποίησης ακεραίων'))+'</p>'+
        p(t('For trigonometry, try ημ, συν and εφ. For truncation toward zero, αποκ, αποκ_α and αποκ_ε select trunc, truncf and truncl. Here α stands for απλή (float) and ε for εκτεταμένη (long double). In ρίζα_δ the δ specifies a double result from dsqrt. The ordinary sqrt is still ρίζα.',
            'Για τις τριγωνομετρικές συναρτήσεις δοκίμασε ημ, συν και εφ. Για αποκοπή προς το μηδέν, οι γραφές αποκ, αποκ_α και αποκ_ε αντιστοιχούν στις trunc, truncf και truncl. Εδώ α σημαίνει απλή ακρίβεια και ε εκτεταμένη. Στη ρίζα_δ το δ δηλώνει αποτέλεσμα διπλής ακρίβειας από τη dsqrt. Η sqrt παραμένει ρίζα.'))+
        p(t('This example requires C23 and dsqrt in <tgmath.h>.', 'Το παράδειγμα απαιτεί C23 και τη dsqrt στην κεφαλίδα <tgmath.h>.'))+
        p(t('The suffix `L` in `9.0L` and `-2.8L` gives the literals type `long double`. The square root returns a `double` printed with `%.0f`. Truncation toward zero gives a `long double` printed with `%.0Lf`. The `.0` requests zero digits after the decimal point. The two spellings of each call give the same result.',
            'Η κατάληξη `L` στα `9.0L` και `-2.8L` δίνει στις σταθερές τύπο `long double`. Η τετραγωνική ρίζα επιστρέφει `double` και τυπώνεται με `%.0f`. Η αποκοπή προς το μηδέν δίνει `long double` και τυπώνεται με `%.0Lf`. Το `.0` ζητά μηδέν δεκαδικά ψηφία. Οι δύο γραφές κάθε κλήσης δίνουν το ίδιο αποτέλεσμα.'))+
        block(sample)+'<h3>'+t('Expected output','Αναμενόμενη έξοδος')+'</h3><pre class="output">3 3 -2 -2</pre>')
    intro = p(t('Read each pair as two ways to write the same program. Choose one version to compile. Predict its output before checking the answer. The numbered lessons use C17. The last short-form example uses C23.',
                'Κάθε ζεύγος δείχνει δύο τρόπους να γράψεις το ίδιο πρόγραμμα. Επίλεξε μία εκδοχή για μεταγλώττιση. Πρόβλεψε την έξοδο πριν δεις την απάντηση. Τα αριθμημένα μαθήματα χρησιμοποιούν C17. Το τελευταίο παράδειγμα σύντομων γραφών χρησιμοποιεί C23.'))
    intro += '<p>'+link('tools.html#compile',t('How to compile and run a program','Πώς να μεταγλωττίσεις και να εκτελέσεις ένα πρόγραμμα'))+'</p>'
    yield 'learn.html', t('Learn C','Μαθήματα C'), intro+''.join(lessons)+types+guide
    tools = section('build',t('Build from source','Μεταγλώττιση του έργου'),
        p(t('On Debian, install build-essential and python3. In the source directory, run the following commands to build the executable and check your system.',
            'Στο Debian εγκατάστησε τα πακέτα build-essential και python3. Στον κατάλογο του πηγαίου κώδικα εκτέλεσε τις παρακάτω εντολές για να δημιουργήσεις το εκτελέσιμο και να ελέγξεις το σύστημα.'))+
        block('make -j"$(nproc)"\n./build/ellinika-c version\n./build/ellinika-c doctor'))
    tools += section('compile',t('Compile a program','Μεταγλώττιση προγράμματος'),
        '<p>'+link('learn.html#first',t('Open the first lesson','Άνοιξε το πρώτο μάθημα'))+'. '+
        t('Save the Ελληνικά-C program as <code>hello.c</code>. Run these commands from the same directory as the Makefile.',
          'Αποθήκευσε το πρόγραμμα σε Ελληνικά-C ως <code>hello.c</code>. Εκτέλεσε τις εντολές από τον κατάλογο που περιέχει το Makefile.')+'</p>'+
        block('./build/ellinika-c compile hello.c -o hello\n./hello')+
        p(t('Compare the translation with the C version and look up printf.',
            'Σύγκρινε τη μετάφραση με την έκδοση σε C και αναζήτησε τη συνάρτηση printf.'))+
        block('./build/ellinika-c translate hello.c\n./build/ellinika-c show printf'))
    tools += section('translate',t('Translate C and C++','Μετάφραση C και C++'),
        p(t('Try both directions with the first lesson. Use --to english for conventional source or --to greek for full Greek names. Use --short or --full to change the spelling of existing Greek names too. Omit -o to preview the result.',
            'Δοκίμασε και τις δύο κατευθύνσεις με το πρώτο μάθημα. Χρησιμοποίησε --to english για συμβατικό κώδικα ή --to greek για πλήρη ελληνικά ονόματα. Με --short ή --full αλλάζεις και τα υπάρχοντα ελληνικά ονόματα. Παράλειψε το -o για προεπισκόπηση.'))+
        block('./build/ellinika-c translate hello.c --to english -o plain.c\n./build/ellinika-c translate plain.c --to greek --short -o short.c\n./build/ellinika-c compile short.c -o short\n./short')+
        p(t('Without a direction, Greek vocabulary or an Ελληνικά-C header selects English output. Otherwise the output is Greek. Use a .cpp file for C++. The translator replaces known tokens and preserves strings and comments. Check macros and local names that match library names, then compile and test the result.',
            'Η αυτόματη επιλογή παράγει συμβατικό κώδικα όταν εντοπίζει ελληνικό λεξιλόγιο ή κεφαλίδα του Ελληνικά-C. Διαφορετικά παράγει ελληνικά ονόματα. Για C++ χρησιμοποίησε αρχείο .cpp. Η μετάφραση διατηρεί τις συμβολοσειρές και τα σχόλια. Έλεγξε τις μακροεντολές και τα τοπικά ονόματα που συμπίπτουν με ονόματα της βιβλιοθήκης. Μετά μεταγλώττισε και δοκίμασε το αποτέλεσμα.')))
    tools += section('cpp',t('Optional C++ compiler','Προαιρετικός μεταγλωττιστής C++'),
        p(t('Install a C++17 compiler and its standard library to run the C++ examples. Set CXX to choose the compiler. Otherwise the CLI checks for g++ beside the executable and then searches PATH.',
            'Για τα παραδείγματα της C++ εγκατάστησε μεταγλωττιστή C++17 και την τυπική βιβλιοθήκη του. Επίλεξε μεταγλωττιστή με τη μεταβλητή CXX. Αλλιώς το πρόγραμμα ψάχνει πρώτα για g++ δίπλα στο εκτελέσιμο και μετά στο PATH.'))+
        block('CXX=g++ ./build/ellinika-c compile examples/cpp-vector.cpp --std c++20 -o build/vector\n./build/vector\nmake test-cpp')+
        '<p>'+link('cpp.html',t('Getting started with C++','Πρώτα βήματα στη C++'))+'</p>')
    tools += section('docs',t('Offline reference','Εγχειρίδιο εκτός σύνδεσης'),
        p(t('The executable includes both editions. Export them together and choose a language on the opening page.',
            'Το εκτελέσιμο περιέχει και τις δύο εκδόσεις. Εξήγαγέ τες μαζί και επίλεξε γλώσσα στην αρχική σελίδα.'))+
        block('./build/ellinika-c docs ./manual\nxdg-open ./manual/index.html\n./build/ellinika-c man ./manual-man\nman -l ./manual-man/ellinika-c-malloc.7'))
    tools += section('checks',t('Diagnostics and portability','Διαγνωστικά και φορητότητα'),
        block('./build/ellinika-c features --std c23\n./build/ellinika-c portability hello.c --std c17\n./build/ellinika-c lint hello.c\n./build/ellinika-c platform validate')+
        p(t('For the project regression suite and the GCC examples, use the following targets. The example tests require GCC with C23 support.',
            'Για τους ελέγχους του έργου και τα παραδείγματα με GCC χρησιμοποίησε τους παρακάτω στόχους. Τα παραδείγματα απαιτούν GCC με υποστήριξη C23.'))+
        block('make test\nmake gcc-examples\nmake validate-native'))
    tools += section('editors',t('Editor support','Υποστήριξη επεξεργαστών κειμένου'),
        block('./build/ellinika-c editor vim\n./build/ellinika-c editor nvim'))
    tools += section('install',t('Optional system installation','Προαιρετική εγκατάσταση στο σύστημα'),
        p(t('Install the command for all users. Use a C compiler for C programs and a C++ compiler for C++ programs.',
            'Εγκατάστησε την εντολή για όλους τους χρήστες. Χρησιμοποίησε μεταγλωττιστή C για τα προγράμματα C και μεταγλωττιστή C++ για τα προγράμματα C++.'))+
        block('sudo make install\nellinika-c version')+
        p(t('To remove the installation later, run this command from the same source directory.',
            'Για απεγκατάσταση εκτέλεσε αργότερα την εντολή από τον ίδιο κατάλογο πηγαίου κώδικα.'))+
        block('sudo make uninstall'))
    tools += section('version', t('Version and Git reminders', 'Έκδοση και υπενθυμίσεις Git'),
        p(t('In the source directory, preview the next versions without editing files.',
            'Στον κατάλογο του πηγαίου κώδικα δες τις επόμενες εκδόσεις χωρίς να αλλάξεις αρχεία.')) +
        block('make help\nmake version\nmake bump') +
        p(t('Before a release commit, choose one command if the version needs to change. Use make bump-patch for fixes, make bump-minor for compatible features or make bump-major for incompatible changes. The command also regenerates the resources.',
            'Πριν από την καταχώριση μιας νέας έκδοσης, διάλεξε μία εντολή αν χρειάζεται αλλαγή αριθμού. Χρησιμοποίησε make bump-patch για διορθώσεις, make bump-minor για συμβατές προσθήκες ή make bump-major για ασύμβατες αλλαγές. Η εντολή δημιουργεί ξανά και τα συνοδευτικά αρχεία.')) +
        p(t('Run make test, review the changes and commit them. Then preview the tag and create it locally. Nothing is pushed.',
            'Εκτέλεσε make test, έλεγξε τις αλλαγές και καταχώρισέ τες στο Git. Έπειτα έλεγξε την ετικέτα και δημιούργησέ την τοπικά. Δεν γίνεται αποστολή.')) +
        block('make tag-preview\nmake tag') +
        p(t('Run make install-hooks once per clone for reminders about the staged version and warnings about mismatched release tags. These messages allow Git to proceed. Run make uninstall-hooks to remove them.',
            'Εκτέλεσε make install-hooks μία φορά σε κάθε τοπικό αντίγραφο για υπενθυμίσεις σχετικά με την έκδοση προς καταχώριση και για προειδοποιήσεις όταν η ετικέτα διαφέρει από την έκδοση. Το Git συνεχίζει κανονικά. Για αφαίρεση δώσε make uninstall-hooks.')))
    tools += section('source-examples', t('Get an example from the binary','Πάρε παράδειγμα από το εκτελέσιμο'),
        p(t('Print a complete example without downloading the source tree. The first command prints Greek C. The second prints conventional C++.',
            'Εμφάνισε πλήρες παράδειγμα χωρίς να κατεβάσεις τον πηγαίο κώδικα του έργου. Η πρώτη εντολή δίνει ελληνική C και η δεύτερη συμβατική C++.'))+
        block('ellinika-c show printf --example\nellinika-c cpp std::span --example=en'))
    yield 'tools.html',t('Installation and tools on Linux','Εγκατάσταση και εργαλεία σε Linux'),tools
    editions=[('K&R',t('Pre-standard historical C, not an ISO edition.','Ιστορική C πριν από την τυποποίηση, όχι έκδοση ISO.')),('C89 / C90',t('The first ANSI/ISO standard baseline, including the classic standard library.','Η πρώτη βάση ANSI/ISO, με την κλασική τυπική βιβλιοθήκη.')),('C95',t('Amendment 1 to C90, with wide-character and alternative-token facilities.','Τροποποίηση 1 της C90, με δυνατότητες ευρέων χαρακτήρων και εναλλακτικών συμβόλων.')),('C99',t('Introduced features including declarations in for initializers, long long, designated initializers and complex arithmetic.','Εισήγαγε μεταξύ άλλων δηλώσεις στον αρχικοποιητή for, long long, καθορισμένους αρχικοποιητές και μιγαδική αριθμητική.')),('C11',t('Added atomic types, generic selection, static assertions and thread facilities, some conditionally supported.','Πρόσθεσε ατομικούς τύπους, γενική επιλογή, στατικές βεβαιώσεις και δυνατότητες νημάτων, ορισμένες υπό προϋποθέσεις.')),('C17',t('A corrective revision of C11 rather than a major new language feature release.','Διορθωτική αναθεώρηση της C11 και όχι έκδοση με μείζονες νέες δυνατότητες.')),('C23',t('Adds features including nullptr, typeof and bit/checked-arithmetic headers; also changes or removes historical facilities. Compiler and libc support must be checked separately.','Προσθέτει δυνατότητες όπως nullptr, typeof και κεφαλίδες bit/ελεγχόμενης αριθμητικής· επίσης αλλάζει ή αφαιρεί ιστορικές δυνατότητες. Ελέγξτε χωριστά μεταγλωττιστή και libc.')),('C2y',t('Working-draft material; do not treat as a published ISO edition.','Υλικό υπό διαμόρφωση· δεν αντιμετωπίζεται ως δημοσιευμένη έκδοση ISO.'))]
    cpp_modes = section('cpp-modes',t('C++ modes and library support','Εκδόσεις C++ και υποστήριξη βιβλιοθήκης'),
        p(t('C++17 is the default. Choose C++20 for concepts and spans, or C++23 for expected. The standards command lists supported vocabulary. The features command tests each known declaration with CXX. The portability command checks names in a file without a compiler.',
            'Η C++17 είναι η προεπιλογή. Επίλεξε C++20 για έννοιες και όψεις span ή C++23 για expected. Η standards εμφανίζει το διαθέσιμο λεξιλόγιο. Η features δοκιμάζει τις γνωστές δηλώσεις με τον CXX. Η portability ελέγχει ονόματα σε αρχείο χωρίς μεταγλωττιστή.'))+
        block('ellinika-c standards c++20\nellinika-c features --std c++20 --json\nellinika-c portability demo.cpp --std c++20'))
    yield 'standards.html',t('C and C++ standards','Πρότυπα C και C++'),p(t('The catalog records the standard profile of each interface. A vocabulary alias does not implement a missing host library function. A successful compiler probe tests that configuration, not complete standards conformance.','Ο κατάλογος καταγράφει το προφίλ προτύπου κάθε διεπαφής. Ένα λεξιλογικό ψευδώνυμο δεν υλοποιεί συνάρτηση που λείπει από τη βιβλιοθήκη του συστήματος. Ένας επιτυχημένος έλεγχος αφορά τη συγκεκριμένη διαμόρφωση, όχι πλήρη συμμόρφωση.'))+'<dl>'+''.join('<dt>'+escape(v)+'</dt><dd>'+p(desc)+'</dd>' for v,desc in editions)+'</dl>'+section('probe',t('Check your host','Ελέγξτε το σύστημά σας'),block('ellinika-c features --std c17\nellinika-c features --std c23 --json')+p(t('The current compiler and headers decide which interfaces are available.','Ο τρέχων μεταγλωττιστής και οι κεφαλίδες καθορίζουν ποιες διεπαφές είναι διαθέσιμες.')))+cpp_modes
