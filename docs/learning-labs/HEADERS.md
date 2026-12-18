# Header-level lessons / Μαθήματα ανά κεφαλίδα

## <assert.h>

**EN:** Diagnostics and programmer assertions

**EL:** Έλεγχοι προϋποθέσεων και διαγνωστικές επιβεβαιώσεις

**Historical context / Ιστορικό:** C89/C90 established assert as a diagnostic macro. NDEBUG disables assertion evaluation; modern C versions retain the mechanism. It is not suitable for validating user input or operations that must always execute.

**Ιστορικό:** Η C89/C90 καθιέρωσε την assert ως διαγνωστικό macro. Με NDEBUG δεν αξιολογείται η συνθήκη. Δεν χρησιμοποιείται για επικύρωση εξωτερικών δεδομένων ή για απαραίτητες παρενέργειες.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <assert.h>
ακέραιος κύρια(κενό) { ακέραιος items=3; βεβαίωσε(items >= 0); επέστρεψε 0; }

```

ISO C:

```c
#include <assert.h>
int main(void) { int items=3; assert(items >= 0); return 0; }
```

## <complex.h>

**EN:** Complex arithmetic and mathematics

**EL:** Μιγαδικοί αριθμοί και μαθηματικές πράξεις

**Historical context / Ιστορικό:** Introduced in C99 for _Complex arithmetic and families such as cabs, creal and cimag. Complex support can depend on compiler/library capabilities; distinguish C arithmetic types from convenience macros.

**Ιστορικό:** Η C99 εισήγαγε την αριθμητική _Complex και συναρτήσεις όπως cabs, creal και cimag. Η διαθεσιμότητα εξαρτάται από compiler και βιβλιοθήκη· οι τύποι είναι μέρος της C, όχι ελληνική επανυλοποίηση.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <complex.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { διπλός complex z=3.0+4.0*I; εμφάνισε("%.0f\n",μέτρο_μιγαδικού(z)); επέστρεψε 0; }

```

ISO C:

```c
#include <complex.h>
#include <stdio.h>
int main(void) { double complex z=3.0+4.0*I; printf("%.0f\n",cabs(z)); return 0; }
```

## <ctype.h>

**EN:** Byte-character classification and case mapping

**EL:** Χαρακτηρισμός byte και μετατροπή πεζών/κεφαλαίων

**Historical context / Ιστορικό:** The classic C90 character classification APIs were designed for single-byte character values and the active C locale. Their argument must be EOF or representable as unsigned char; raw signed char with a negative value is invalid. This is not a Unicode character-processing library.

**Ιστορικό:** Η C90 τυποποίησε ταξινόμηση χαρακτήρων προσανατολισμένη σε τιμές byte και στο ενεργό locale. Το όρισμα πρέπει να είναι EOF ή τιμή unsigned char. Δεν αναλύει χαρακτήρες Unicode σε πολυ-byte UTF-8.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <ctype.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { απρόσημος χαρακτήρας c='7'; εμφάνισε("%d\n", !!είναι_ψηφίο(c)); επέστρεψε 0; }

```

ISO C:

```c
#include <ctype.h>
#include <stdio.h>
int main(void) { unsigned char c='7'; printf("%d\n", !!isdigit(c)); return 0; }
```

## <errno.h>

**EN:** Thread-associated error reporting convention

**EL:** Κωδικοί σφαλμάτων βιβλιοθήκης

**Historical context / Ιστορικό:** The C90 errno facility records certain library errors. Functions do not necessarily clear errno on success; set it to zero before a documented operation when needed, and inspect the result together with errno before further library calls.

**Ιστορικό:** Η errno αποτελεί μηχανισμό αναφοράς σφαλμάτων από τη C90. Δεν μηδενίζεται πάντα σε επιτυχία· έλεγξε πρώτα την τιμή επιστροφής και μετά την errno, πριν από άλλες κλήσεις.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { errno=0; χαρακτήρας *end; (κενό)κείμενο_σε_μακρύ("999999999999999999999999999999",&end,10); εμφάνισε("%d\n",errno==ERANGE); επέστρεψε 0; }

```

ISO C:

```c
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
int main(void) { errno=0; char *end; (void)strtol("999999999999999999999999999999",&end,10); printf("%d\n",errno==ERANGE); return 0; }
```

## <fenv.h>

**EN:** Floating-point exceptions and rounding environment

**EL:** Περιβάλλον κινητής υποδιαστολής

**Historical context / Ιστορικό:** Added in C99 to expose rounding direction, exception flags and environment save/restore. IEC 60559 support and compiler optimization settings determine which facilities behave as expected; FENV_ACCESS may be necessary.

**Ιστορικό:** Προστέθηκε στην C99 για κατεύθυνση στρογγυλοποίησης, flags εξαιρέσεων και αποθήκευση περιβάλλοντος. Η εφαρμογή εξαρτάται από IEC 60559 και τις ρυθμίσεις βελτιστοποίησης.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <fenv.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { ακέραιος mode=πάρε_στρογγυλοποίηση(); εμφάνισε("%s\n",mode==-1?"unsupported":"rounding mode available"); επέστρεψε 0; }

```

ISO C:

```c
#include <fenv.h>
#include <stdio.h>
int main(void) { int mode=fegetround(); printf("%s\n",mode==-1?"unsupported":"rounding mode available"); return 0; }
```

## <float.h>

**EN:** Floating-point representation limits

**EL:** Όρια αναπαράστασης κινητής υποδιαστολής

**Historical context / Ιστορικό:** C90 defined limits such as DBL_MAX and DBL_EPSILON. C99/C11/C23 extended the floating-point model and associated macros. Never assume all implementations use the same radix or precision.

**Ιστορικό:** Η C90 όρισε όρια όπως DBL_MAX και DBL_EPSILON. Οι επόμενες εκδόσεις εμπλούτισαν τα χαρακτηριστικά κινητής υποδιαστολής. Μην θεωρείς ότι όλα τα συστήματα έχουν ίδια ακρίβεια ή βάση.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <float.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { εμφάνισε("DBL_DIG=%d\n",DBL_DIG); επέστρεψε 0; }

```

ISO C:

```c
#include <float.h>
#include <stdio.h>
int main(void) { printf("DBL_DIG=%d\n",DBL_DIG); return 0; }
```

## <inttypes.h>

**EN:** Portable integer conversions and format strings

**EL:** Φορητές μετατροπές και μορφοποίηση ακεραίων

**Historical context / Ιστορικό:** C99 introduced exact/least/fast integer type families and matching PRI/SCN format macros. These avoid assumptions such as int64_t always being long on every ABI.

**Ιστορικό:** Η C99 πρόσθεσε οικογένειες ακεραίων και macro μορφοποίησης PRI/SCN. Έτσι αποφεύγουμε τη λανθασμένη υπόθεση ότι κάθε int64_t αντιστοιχεί παντού σε long.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <inttypes.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { int64_t n=12345; εμφάνισε("%" PRId64 "\n",n); επέστρεψε 0; }

```

ISO C:

```c
#include <inttypes.h>
#include <stdio.h>
int main(void) { int64_t n=12345; printf("%" PRId64 "\n",n); return 0; }
```

## <iso646.h>

**EN:** Alternative textual spellings for operators

**EL:** Εναλλακτικές γραπτές μορφές τελεστών

**Historical context / Ιστορικό:** Added by the 1995 amendment to C90 for environments whose character sets or keyboards made some punctuation awkward. Names like and/or/not are macros, not a new boolean operator model.

**Ιστορικό:** Η τροποποίηση C95 εισήγαγε ονόματα όπως and/or/not για περιβάλλοντα με περιορισμένα σύνολα χαρακτήρων. Πρόκειται για macro-εναλλακτικές των ίδιων τελεστών.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <iso646.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { αν (1 and 1) εμφάνισε_γραμμή("both true"); επέστρεψε 0; }

```

ISO C:

```c
#include <iso646.h>
#include <stdio.h>
int main(void) { if (1 and 1) puts("both true"); return 0; }
```

## <limits.h>

**EN:** Integer representation and object-size limits

**EL:** Όρια ακέραιων τύπων

**Historical context / Ιστορικό:** C89/C90 standardized macros such as CHAR_BIT, INT_MAX and LONG_MIN. Widths may differ by ABI; CHAR_BIT is at least eight, not necessarily exactly eight.

**Ιστορικό:** Η C89/C90 όρισε CHAR_BIT, INT_MAX και άλλα όρια. Τα εύρη μεταβάλλονται ανά ABI· το CHAR_BIT είναι τουλάχιστον οκτώ, όχι υποχρεωτικά οκτώ.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { εμφάνισε("CHAR_BIT=%d\n",CHAR_BIT); επέστρεψε 0; }

```

ISO C:

```c
#include <limits.h>
#include <stdio.h>
int main(void) { printf("CHAR_BIT=%d\n",CHAR_BIT); return 0; }
```

## <locale.h>

**EN:** Locale-dependent formatting and conventions

**EL:** Τοπικές ρυθμίσεις μορφοποίησης

**Historical context / Ιστορικό:** C90 introduced setlocale and localeconv. Changing the process locale affects classification, numeric formatting and conversions; portable programs should control locale deliberately and consider concurrency.

**Ιστορικό:** Η C90 πρόσθεσε setlocale και localeconv. Αλλαγή locale επηρεάζει ταξινόμηση, αριθμητική μορφοποίηση και μετατροπές· χρειάζεται προσοχή σε ταυτόχρονες εκτελέσεις.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <locale.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { αν (!όρισε_τοπικές_ρυθμίσεις(LC_ALL,"C")) επέστρεψε 1; εμφάνισε("decimal: %s\n",στοιχεία_τοπικών_ρυθμίσεων()->decimal_point); επέστρεψε 0; }

```

ISO C:

```c
#include <locale.h>
#include <stdio.h>
int main(void) { if (!setlocale(LC_ALL,"C")) return 1; printf("decimal: %s\n",localeconv()->decimal_point); return 0; }
```

## <math.h>

**EN:** Real floating-point mathematical functions

**EL:** Συναρτήσεις πραγματικών αριθμών

**Historical context / Ιστορικό:** C90 standardized a core family such as sqrt, sin, cos, exp and log. C99 expanded precision-specific and classification families; domain/range errors and floating-point flags still matter. Some Unix linkers require -lm.

**Ιστορικό:** Η C90 τυποποίησε sqrt, sin, cos, exp και log. Η C99 επέκτεινε τους τύπους ακρίβειας και την ταξινόμηση· παραμένουν σφάλματα περιοχής/εύρους και, σε ορισμένα Unix, απαιτείται -lm.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <math.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { εμφάνισε("%.0f\n",υποτείνουσα(3.0,4.0)); επέστρεψε 0; }

```

ISO C:

```c
#include <math.h>
#include <stdio.h>
int main(void) { printf("%.0f\n",hypot(3.0,4.0)); return 0; }
```

## <setjmp.h>

**EN:** Nonlocal jump control

**EL:** Μη τοπική μεταφορά ελέγχου

**Historical context / Ιστορικό:** setjmp and longjmp date to C89/C90. They can bypass structured cleanup; automatic local variables modified after setjmp may have indeterminate values unless properly volatile. Never longjmp into a function that has returned.

**Ιστορικό:** Οι setjmp/longjmp τυποποιήθηκαν στην C89/C90. Παρακάμπτουν τοπική ροή καθαρισμού· ορισμένες τοπικές μεταβλητές μπορεί να έχουν απροσδιόριστη τιμή. Απαγορεύεται άλμα σε συνάρτηση που έχει επιστρέψει.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <setjmp.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { jmp_buf env; αν (setjmp(env)==0) μη_τοπικό_άλμα(env,1); εμφάνισε_γραμμή("resumed"); επέστρεψε 0; }

```

ISO C:

```c
#include <setjmp.h>
#include <stdio.h>
int main(void) { jmp_buf env; if (setjmp(env)==0) longjmp(env,1); puts("resumed"); return 0; }
```

## <signal.h>

**EN:** Asynchronous signal handling facilities

**EL:** Διαχείριση ασύγχρονων σημάτων

**Historical context / Ιστορικό:** C90 specified signal, raise and sig_atomic_t. Handlers have strict restrictions on what they may access or call; the behavior of signal disposition is partly implementation-dependent. This is not a replacement for POSIX sigaction.

**Ιστορικό:** Η C90 καθόρισε signal, raise και sig_atomic_t. Οι handlers έχουν αυστηρούς περιορισμούς και μέρος της συμπεριφοράς εξαρτάται από την υλοποίηση· δεν υποκαθιστούν το POSIX sigaction.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <signal.h>
#include <stdio.h>
στατικός ευμετάβλητος sig_atomic_t caught=0;
στατικός κενό handler(ακέραιος number) { (κενό)number; caught=1; }
ακέραιος κύρια(κενό) { αν (όρισε_χειριστή_σήματος(SIGINT,handler)==SIG_ERR) επέστρεψε 1; αν (σήκωσε_σήμα(SIGINT)) επέστρεψε 1; εμφάνισε_γραμμή(caught?"handled":"not handled"); επέστρεψε 0; }

```

ISO C:

```c
#include <signal.h>
#include <stdio.h>
static volatile sig_atomic_t caught=0;
static void handler(int number) { (void)number; caught=1; }
int main(void) { if (signal(SIGINT,handler)==SIG_ERR) return 1; if (raise(SIGINT)) return 1; puts(caught?"handled":"not handled"); return 0; }
```

## <stdalign.h>

**EN:** Alignment keyword compatibility layer

**EL:** Συμβατότητα ορθογραφίας στοίχισης

**Historical context / Ιστορικό:** C11 supplied alignas and alignof macros wrapping _Alignas and _Alignof. In C23 these names are language keywords and the compatibility macros are no longer required.

**Ιστορικό:** Η C11 πρόσθεσε macros alignas/alignof για _Alignas/_Alignof. Στην C23 τα ονόματα αποτελούν λέξεις-κλειδιά και οι παλιές macro-γέφυρες δεν χρειάζονται.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdalign.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { εμφάνισε("alignment: %zu\n",(τύπος_μεγέθους)alignof(διπλός)); επέστρεψε 0; }

```

ISO C:

```c
#include <stdalign.h>
#include <stdio.h>
int main(void) { printf("alignment: %zu\n",(size_t)alignof(double)); return 0; }
```

## <stdarg.h>

**EN:** Functions accepting variable argument lists

**EL:** Συναρτήσεις μεταβλητών ορισμάτων

**Historical context / Ιστορικό:** C89/C90 standardized va_list, va_start, va_arg and va_end. The callee has no runtime type information for unnamed arguments; default promotions and exact va_arg types are essential.

**Ιστορικό:** Η C89/C90 τυποποίησε va_list, va_start, va_arg και va_end. Δεν υπάρχει δυναμικός έλεγχος τύπων για πρόσθετα ορίσματα· οι προαγωγές τύπων είναι κρίσιμες.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdarg.h>
#include <stdio.h>
στατικός ακέραιος total(ακέραιος n, ...) { va_list a; va_start(a,n); ακέραιος sum=0; για(ακέραιος i=0;i<n;i++) sum+=va_arg(a,ακέραιος); va_end(a); επέστρεψε sum; }
ακέραιος κύρια(κενό) { εμφάνισε("%d\n",total(3,2,3,4)); επέστρεψε 0; }

```

ISO C:

```c
#include <stdarg.h>
#include <stdio.h>
static int total(int n, ...) { va_list a; va_start(a,n); int sum=0; for(int i=0;i<n;i++) sum+=va_arg(a,int); va_end(a); return sum; }
int main(void) { printf("%d\n",total(3,2,3,4)); return 0; }
```

## <stdatomic.h>

**EN:** Atomic objects and memory ordering

**EL:** Ατομικά αντικείμενα και κανόνες μνήμης

**Historical context / Ιστορικό:** C11 established the memory model and atomic operations. Relaxed, acquire/release and sequentially consistent orders serve different synchronization needs. C17 deprecated ATOMIC_VAR_INIT and C23 removed it from the current surface.

**Ιστορικό:** Η C11 καθιέρωσε μοντέλο μνήμης και ατομικές πράξεις. Τα relaxed, acquire/release και seq_cst έχουν διαφορετικές εγγυήσεις. Το ATOMIC_VAR_INIT υποβαθμίστηκε στην C17 και αφαιρέθηκε από την τρέχουσα διεπαφή C23.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdatomic.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { atomic_int count=0; atomic_fetch_add(&count,2); εμφάνισε("%d\n",atomic_load(&count)); επέστρεψε 0; }

```

ISO C:

```c
#include <stdatomic.h>
#include <stdio.h>
int main(void) { atomic_int count=0; atomic_fetch_add(&count,2); printf("%d\n",atomic_load(&count)); return 0; }
```

## <stdbit.h>

**EN:** Bit utilities for unsigned integer types

**EL:** Λειτουργίες bit για απρόσημους ακεραίους

**Historical context / Ιστορικό:** Added in C23 with portable bit counts and related operations. As a new standard header, it may not exist in older system C libraries even if the compiler accepts -std=c23.

**Ιστορικό:** Προστέθηκε στην C23 με πράξεις μέτρησης bit και συναφείς λειτουργίες. Ενδέχεται να λείπει από παλαιότερες libc ακόμη και αν ο compiler δέχεται C23.

**C23-only demonstration: run only when compiler and libc provide this header. / Παράδειγμα μόνο C23: απαιτεί compiler και libc με αυτή την κεφαλίδα.**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdbit.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { εμφάνισε("%u\n",stdc_count_ones(0xFu)); επέστρεψε 0; }

```

ISO C:

```c
#include <stdbit.h>
#include <stdio.h>
int main(void) { printf("%u\n",stdc_count_ones(0xFu)); return 0; }
```

## <stdbool.h>

**EN:** Boolean spelling compatibility

**EL:** Συμβατότητα γραφής λογικών τιμών

**Historical context / Ιστορικό:** Introduced in C99 to define bool/true/false convenience macros over _Bool. C23 promotes bool, true and false to language spellings and removes the old compatibility macros.

**Ιστορικό:** Η C99 πρόσθεσε macros bool/true/false πάνω στον _Bool. Η C23 τα καθιερώνει ως γλωσσικές ορθογραφίες και αφαιρεί τα παλιά compatibility macros.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdbool.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { bool good=true; εμφάνισε("%d\n",good); επέστρεψε 0; }

```

ISO C:

```c
#include <stdbool.h>
#include <stdio.h>
int main(void) { bool good=true; printf("%d\n",good); return 0; }
```

## <stdckdint.h>

**EN:** Checked integer arithmetic without silent overflow

**EL:** Ελεγμένη αριθμητική ακεραίων

**Historical context / Ιστορικό:** C23 introduces ckd_add, ckd_sub and ckd_mul, reporting overflow without invoking signed-overflow undefined behavior. Check host support before compiling these examples.

**Ιστορικό:** Η C23 εισήγαγε ckd_add, ckd_sub, ckd_mul που αναφέρουν υπερχείλιση χωρίς undefined behavior από signed overflow. Απαιτείται έλεγχος υποστήριξης της libc.

**C23-only demonstration: run only when compiler and libc provide this header. / Παράδειγμα μόνο C23: απαιτεί compiler και libc με αυτή την κεφαλίδα.**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdckdint.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { ακέραιος result=0; bool overflow=ckd_add(&result,INT_MAX,1); εμφάνισε("overflow=%d\n",overflow); επέστρεψε 0; }

```

ISO C:

```c
#include <stdckdint.h>
#include <limits.h>
#include <stdio.h>
int main(void) { int result=0; bool overflow=ckd_add(&result,INT_MAX,1); printf("overflow=%d\n",overflow); return 0; }
```

## <stddef.h>

**EN:** Core portable sizes, offsets and null constants

**EL:** Μεγέθη, μετατοπίσεις δομών και μηδενικοί δείκτες

**Historical context / Ιστορικό:** C89/C90 defined fundamental facilities such as size_t, ptrdiff_t and offsetof. The type of size_t is implementation-defined; format it using %zu from C99 onward.

**Ιστορικό:** Η C89/C90 εισήγαγε βασικές διεπαφές όπως size_t, ptrdiff_t και offsetof. Ο υποκείμενος τύπος του size_t εξαρτάται από το σύστημα· για εμφάνιση χρησιμοποίησε %zu από C99.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stddef.h>
#include <stdio.h>
δομή record { χαρακτήρας tag; ακέραιος value; };
ακέραιος κύρια(κενό) { εμφάνισε("value offset: %zu\n",μετατόπιση_μέλους(δομή record,value)); επέστρεψε 0; }

```

ISO C:

```c
#include <stddef.h>
#include <stdio.h>
struct record { char tag; int value; };
int main(void) { printf("value offset: %zu\n",offsetof(struct record,value)); return 0; }
```

## <stdint.h>

**EN:** Fixed-width, minimum-width and pointer-width integer types

**EL:** Τύποι ακεραίων με εγγυήσεις πλάτους

**Historical context / Ιστορικό:** Introduced in C99. Exact-width types are available only when the implementation supports that width without padding; minimum-width and fast-width families offer more flexible portability.

**Ιστορικό:** Η C99 εισήγαγε τύπους ακριβούς, ελάχιστου και ταχύτερου πλάτους. Οι exact-width τύποι υπάρχουν μόνο όταν η υλοποίηση διαθέτει το συγκεκριμένο πλάτος.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdint.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { uint_least32_t n=42; εμφάνισε("%ju\n",(uintmax_t)n); επέστρεψε 0; }

```

ISO C:

```c
#include <stdint.h>
#include <stdio.h>
int main(void) { uint_least32_t n=42; printf("%ju\n",(uintmax_t)n); return 0; }
```

## <stdio.h>

**EN:** Buffered streams, files and formatted input/output

**EL:** Ροές αρχείων και μορφοποιημένη είσοδος/έξοδος

**Historical context / Ιστορικό:** The C89/C90 standard library formalized Unix-era stream I/O, printf and scanf, character/file operations and buffering. C99 added snprintf/vsnprintf. Always distinguish formatted text from raw bytes, check error returns, and remember streams may buffer writes.

**Ιστορικό:** Η C89/C90 τυποποίησε ροές, printf/scanf, αρχεία και buffering με ρίζες στο Unix. Η C99 πρόσθεσε snprintf/vsnprintf. Ξεχώρισε κείμενο από bytes, έλεγξε σφάλματα και θυμήσου ότι η εγγραφή μπορεί να παραμένει προσωρινά σε buffer.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { ακέραιος n=7; εμφάνισε("count=%03d; ratio=%.2f\n",n,2.5); επέστρεψε 0; }

```

ISO C:

```c
#include <stdio.h>
int main(void) { int n=7; printf("count=%03d; ratio=%.2f\n",n,2.5); return 0; }
```

## <stdlib.h>

**EN:** Allocation, conversions, sorting and program lifecycle

**EL:** Μνήμη, μετατροπές, ταξινόμηση και κύκλος ζωής

**Historical context / Ιστορικό:** C90 consolidated malloc/free, conversions, qsort and process exit APIs. C99 introduced additional conversions/aligned features in later editions; C23 adds selected interfaces such as free_sized. realloc(ptr,0) is undefined in C23; check target availability.

**Ιστορικό:** Η C90 συγκέντρωσε δέσμευση μνήμης, μετατροπές, qsort και τερματισμό. Νεότερα πρότυπα προσέθεσαν διεπαφές· η C23 περιλαμβάνει free_sized. Η realloc(ptr,0) είναι undefined στην C23· απαιτείται έλεγχος υλοποίησης.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdlib.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { ακέραιος *values=δέσμευσε(3*μέγεθος *values); αν(!values)επέστρεψε 1; values[0]=2;values[1]=3;values[2]=5; εμφάνισε("%d\n",values[0]+values[1]+values[2]); αποδέσμευσε(values);επέστρεψε 0; }

```

ISO C:

```c
#include <stdlib.h>
#include <stdio.h>
int main(void) { int *values=malloc(3*sizeof *values); if(!values)return 1; values[0]=2;values[1]=3;values[2]=5; printf("%d\n",values[0]+values[1]+values[2]); free(values);return 0; }
```

## <stdnoreturn.h>

**EN:** Historic no-return annotation bridge

**EL:** Ιστορική επισήμανση συνάρτησης χωρίς επιστροφή

**Historical context / Ιστορικό:** C11 introduced the noreturn macro expanding to _Noreturn. C23 deprecates this compatibility header/spelling in favor of the [[noreturn]] attribute.

**Ιστορικό:** Η C11 πρόσθεσε το macro noreturn για _Noreturn. Η C23 το χαρακτηρίζει παρωχημένο υπέρ του attribute [[noreturn]].

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <stdnoreturn.h>
#include <stdlib.h>
noreturn κενό stop(κενό) { έξοδος(0); }
ακέραιος κύρια(κενό) { stop(); }

```

ISO C:

```c
#include <stdnoreturn.h>
#include <stdlib.h>
noreturn void stop(void) { exit(0); }
int main(void) { stop(); }
```

## <string.h>

**EN:** Byte strings and raw memory operations

**EL:** Συμβολοσειρές byte και ακατέργαστη μνήμη

**Historical context / Ιστορικό:** C90 standardized memcpy, memmove, strlen, strcmp and related APIs. None counts Unicode characters; strlen counts bytes. C23 adds some previously widespread interfaces and explicit memory-clearing facilities, subject to libc support.

**Ιστορικό:** Η C90 τυποποίησε memcpy, memmove, strlen, strcmp. Η strlen μετρά byte και όχι χαρακτήρες Unicode. Η C23 πρόσθεσε ορισμένες ευρέως χρησιμοποιούμενες διεπαφές και λειτουργίες ρητής εκκαθάρισης μνήμης.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <string.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { χαρακτήρας text[10]="abcd"; μετακίνησε_μνήμη(text+1,text,4); text[5]='\0'; εμφάνισε("%s\n",text); επέστρεψε 0; }

```

ISO C:

```c
#include <string.h>
#include <stdio.h>
int main(void) { char text[10]="abcd"; memmove(text+1,text,4); text[5]='\0'; printf("%s\n",text); return 0; }
```

## <tgmath.h>

**EN:** Precision-sensitive generic mathematical macros

**EL:** Μαθηματικές πράξεις ανάλογα με τον τύπο

**Historical context / Ιστορικό:** C99 introduced type-generic macros selecting among float, double, long double and complex math families by argument type. C11 _Generic is a separate language construct.

**Ιστορικό:** Η C99 πρόσθεσε macros που επιλέγουν μαθηματικές συναρτήσεις ανάλογα με float/double/long double ή complex τύπους. Το _Generic της C11 είναι διαφορετική γλωσσική δυνατότητα.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <tgmath.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { πραγματικός n=81.0f; εμφάνισε("%.1f\n",(διπλός)ρίζα(n)); επέστρεψε 0; }

```

ISO C:

```c
#include <tgmath.h>
#include <stdio.h>
int main(void) { float n=81.0f; printf("%.1f\n",(double)sqrt(n)); return 0; }
```

## <threads.h>

**EN:** C language-level threads and synchronization

**EL:** Νήματα και συγχρονισμός της C

**Historical context / Ιστορικό:** C11 added thrd_t, mtx_t, cnd_t and thread-local facilities. Implementations may differ in support; availability is not proven by the header name alone. Thread-safety and data-race rules still apply.

**Ιστορικό:** Η C11 πρόσθεσε thrd_t, mtx_t, cnd_t και σχετικά εργαλεία. Η διαθεσιμότητα διαφέρει ανά σύστημα· οι κανόνες για races και συγχρονισμό παραμένουν υποχρεωτικοί.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <threads.h>
#include <stdio.h>
στατικός ακέραιος worker(κενό *data) { ακέραιος *n=data; *n=42; επέστρεψε 0; }
ακέραιος κύρια(κενό) { thrd_t thread; ακέραιος n=0,rc=0; αν(δημιούργησε_νήμα(&thread,worker,&n)!=thrd_success)επέστρεψε 1; αν(περίμενε_νήμα(thread,&rc)!=thrd_success)επέστρεψε 1; εμφάνισε("%d\n",n);επέστρεψε rc; }

```

ISO C:

```c
#include <threads.h>
#include <stdio.h>
static int worker(void *data) { int *n=data; *n=42; return 0; }
int main(void) { thrd_t thread; int n=0,rc=0; if(thrd_create(&thread,worker,&n)!=thrd_success)return 1; if(thrd_join(thread,&rc)!=thrd_success)return 1; printf("%d\n",n);return rc; }
```

## <time.h>

**EN:** Calendar time, broken-down time and processor time

**EL:** Ημερολογιακός και υπολογιστικός χρόνος

**Historical context / Ιστορικό:** C90 provided time_t, struct tm, time, clock, localtime and strftime. C11 added timespec_get; C23 extends time facilities. clock measures processor time, not necessarily elapsed wall time.

**Ιστορικό:** Η C90 πρόσθεσε time_t, tm, time, clock, localtime και strftime. Η C11 πρόσθεσε timespec_get και η C23 επεκτάσεις. Η clock μετρά χρόνο επεξεργαστή, όχι απαραίτητα πραγματική διάρκεια.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <time.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { τύπος_χρόνου now=χρόνος(ουδέν); αν(now==(τύπος_χρόνου)-1) επέστρεψε 1; εμφάνισε_γραμμή("time available");επέστρεψε 0; }

```

ISO C:

```c
#include <time.h>
#include <stdio.h>
int main(void) { time_t now=time(NULL); if(now==(time_t)-1) return 1; puts("time available");return 0; }
```

## <uchar.h>

**EN:** UTF-oriented character types and conversions

**EL:** Τύποι χαρακτήρων Unicode και μετατροπές

**Historical context / Ιστορικό:** C11 added char16_t/char32_t and conversion functions. C23 adds char8_t and UTF-8 conversion interfaces. Encoding behavior depends on the active multibyte encoding and conversion state.

**Ιστορικό:** Η C11 εισήγαγε char16_t/char32_t και μετατροπές. Η C23 πρόσθεσε char8_t και αντίστοιχες λειτουργίες UTF-8. Η μετατροπή εξαρτάται από encoding και κατάσταση.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <uchar.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { char16_t word[]=u"C99"; εμφάνισε("%zu\n",μέγεθος word/μέγεθος word[0]-1);επέστρεψε 0; }

```

ISO C:

```c
#include <uchar.h>
#include <stdio.h>
int main(void) { char16_t word[]=u"C99"; printf("%zu\n",sizeof word/sizeof word[0]-1);return 0; }
```

## <wchar.h>

**EN:** Wide-character strings and multibyte conversions

**EL:** Ευρείς χαρακτήρες και μετατροπές πολλαπλών byte

**Historical context / Ιστορικό:** The 1995 amendment to C90 established the wide-character library. wchar_t is an implementation type and does not guarantee UTF-16 or UTF-32; conversions depend on locale and state.

**Ιστορικό:** Η τροποποίηση C95 καθιέρωσε τη βιβλιοθήκη ευρέων χαρακτήρων. Ο wchar_t δεν εγγυάται UTF-16 ή UTF-32· οι μετατροπές εξαρτώνται από locale και κατάσταση.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <wchar.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { σταθερός wchar_t *text=L"abc"; εμφάνισε("%zu\n",μήκος_ευρέος_κειμένου(text));επέστρεψε 0; }

```

ISO C:

```c
#include <wchar.h>
#include <stdio.h>
int main(void) { const wchar_t *text=L"abc"; printf("%zu\n",wcslen(text));return 0; }
```

## <wctype.h>

**EN:** Wide-character classification and mappings

**EL:** Χαρακτηρισμός και μετατροπές ευρέων χαρακτήρων

**Historical context / Ιστορικό:** C95 added wide-character classification and transformations. The locale may affect results; do not assume every Unicode code point is handled independently of host libraries.

**Ιστορικό:** Η C95 πρόσθεσε ταξινόμηση και μετατροπές ευρέων χαρακτήρων. Το αποτέλεσμα εξαρτάται συχνά από το locale και τη βιβλιοθήκη συστήματος.

**C17-compatible example (subject to target library support). / Παράδειγμα συμβατό με C17 (εφόσον υπάρχει η κατάλληλη βιβλιοθήκη).**

Ελληνικά-C:

```c
#include <ellinika-c/ελληνικά.h>
#include <wctype.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { εμφάνισε("%d\n",!!είναι_ευρύ_γράμμα(L'A'));επέστρεψε 0; }

```

ISO C:

```c
#include <wctype.h>
#include <stdio.h>
int main(void) { printf("%d\n",!!iswalpha(L'A'));return 0; }
```
