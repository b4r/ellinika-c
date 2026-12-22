#ifndef ELLINIKA_C_ELLINIKA_STDLIB_H
#define ELLINIKA_C_ELLINIKA_STDLIB_H

/* Generated Ελληνικά-C aliases for <stdlib.h>. */
#include <stdlib.h>

/* bsearch — Εκτελεί δυαδική αναζήτηση σε ταξινομημένο πίνακα με συμβατή συνάρτηση σύγκρισης. */
#define δυαδική_αναζήτηση bsearch
#define δυαν bsearch

/* qsort — Ταξινομεί πίνακα με συνάρτηση σύγκρισης του χρήστη. */
#define ταξινόμησε qsort
#define ταξ qsort

/* atof — Μετατρέπει συμβολοσειρά της C σε `double` χωρίς αξιόπιστη αναφορά σφάλματος. */
#define κείμενο_σε_πραγματικό_απλά atof
#define κ_πρ atof

/* atoi — Μετατρέπει συμβολοσειρά της C σε `int` χωρίς αξιόπιστη αναφορά σφάλματος. */
#define κείμενο_σε_ακέραιο_απλά atoi
#define κ_ακ atoi

/* atol — Μετατρέπει συμβολοσειρά της C σε `long` χωρίς αξιόπιστη αναφορά σφάλματος. */
#define κείμενο_σε_μακρύ_απλά atol
#define κ_μακ atol

/* atoll — Μετατρέπει συμβολοσειρά της C σε `long long` χωρίς αξιόπιστη αναφορά σφάλματος. */
#define κείμενο_σε_πολύ_μακρύ_απλά atoll
#define κ_μμακ atoll

/* MB_CUR_MAX — Μέγιστο πλήθος μπάιτ ενός χαρακτήρα στην τρέχουσα τοπική ρύθμιση. */
#define μέγιστο_μήκος_πολυμπάιτου_στην_τρέχουσα_τοπική_ρύθμιση MB_CUR_MAX
#define πολυβ_τρ_μεγ MB_CUR_MAX
#define μέγιστο_multibyte_τρέχοντος_locale MB_CUR_MAX

/* mblen — Υπολογίζει το μήκος σε μπάιτ του επόμενου χαρακτήρα στην τρέχουσα κωδικοποίηση. */
#define μήκος_πολυμπάιτου_χαρακτήρα mblen
#define μήκ_πβ mblen
#define μήκος_πολυbyte_χαρακτήρα mblen

/* mbstowcs — Μετατρέπει συμβολοσειρά πολλαπλών μπάιτ σε συμβολοσειρά ευρέων χαρακτήρων. */
#define πολυμπάιτο_κείμενο_σε_ευρύ mbstowcs
#define πβ_ευκ mbstowcs
#define πολυbyte_κείμενο_σε_ευρύ mbstowcs

/* mbtowc — Μετατρέπει μια ακολουθία από μπάιτ σε ευρύ χαρακτήρα. */
#define πολυμπάιτο_σε_ευρύ mbtowc
#define πβ_ευ mbtowc
#define πολυbyte_σε_ευρύ mbtowc

/* strfromd — Μετατρέπει `double` σε byte string με περιορισμένη printf-like μορφή. */
#define μορφοποίησε_διπλό strfromd
#define καπό_δ strfromd

/* strfromf — Μετατρέπει `float` σε byte string με περιορισμένη printf-like μορφή. */
#define μορφοποίησε_πραγματικό strfromf
#define καπό_α strfromf

/* strfroml — Μετατρέπει `long double` σε byte string με περιορισμένη printf-like μορφή. */
#define μορφοποίησε_μακρύ_διπλό strfroml
#define καπό_ε strfroml

/* strtod — Μετατρέπει αρχική αριθμητική τιμή κινητής υποδιαστολής και εντοπίζει το τέλος της μετατροπής. */
#define κείμενο_σε_διπλό strtod
#define κσε_δ strtod

/* strtof — Μετατρέπει την αρχή μιας συμβολοσειράς σε τιμή τύπου `float` και μπορεί να δείξει πού σταμάτησε η μετατροπή. */
#define κείμενο_σε_απλή_ακρίβεια strtof
#define κσε_α strtof
#define κείμενο_σε_float strtof

/* strtol — Μετατρέπει κείμενο σε `long` με έλεγχο βάσης και θέσης λήξης. */
#define κείμενο_σε_μακρύ strtol
#define κσε_μ strtol

/* strtold — Μετατρέπει το αρχικό αριθμητικό τμήμα του κειμένου σε τιμή τύπου `long double`. */
#define κείμενο_σε_εκτεταμένο_πραγματικό strtold
#define κσε_ε strtold

/* strtoll — Μετατρέπει το αρχικό αριθμητικό τμήμα του κειμένου σε τιμή τύπου `long long` με την επιλεγμένη βάση. */
#define κείμενο_σε_πολύ_μακρύ strtoll
#define κσε_μμ strtoll

/* strtoul — Μετατρέπει κείμενο σε unsigned long με επιλεγμένη βάση και προαιρετικό δείκτη τέλους. */
#define κείμενο_σε_απρόσημο_μακρύ strtoul
#define κσε_αμ strtoul

/* strtoull — Μετατρέπει το αρχικό αριθμητικό τμήμα του κειμένου σε τιμή τύπου `unsigned long long`. */
#define κείμενο_σε_απρόσημο_πολύ_μακρύ strtoull
#define κσε_αμμ strtoull

/* wcstombs — Μετατρέπει συμβολοσειρά ευρέων χαρακτήρων σε συμβολοσειρά πολλαπλών μπάιτ. */
#define ευρύ_κείμενο_σε_πολυμπάιτο wcstombs
#define ευκ_πβ wcstombs
#define ευρύ_κείμενο_σε_πολυbyte wcstombs

/* wctomb — Μετατρέπει έναν ευρύ χαρακτήρα σε ακολουθία από μπάιτ. */
#define ευρύ_σε_πολυμπάιτο wctomb
#define ευ_πβ wctomb
#define ευρύ_σε_πολυbyte wctomb

/* abs — Υπολογίζει την απόλυτη τιμή ενός int όταν το αποτέλεσμα χωρά στον τύπο. */
#define απόλυτο abs
#define απολ abs

/* div — Υπολογίζει πηλίκο και υπόλοιπο μαζί, με αποκοπή του πηλίκου προς το μηδέν. */
#define διαίρεση_ακεραίων div
#define διακ div

/* div_t — Δομή αποτελέσματος `div` με πηλίκο και υπόλοιπο. */
#define αποτέλεσμα_διαίρεσης div_t
#define τύπ_διακ div_t

/* labs — Επιστρέφει απόλυτη τιμή `long`. */
#define απόλυτο_μακρύ labs
#define μ_απολ labs

/* ldiv — Υπολογίζει πηλίκο και υπόλοιπο δύο `long` μαζί. */
#define διαίρεση_μακρών ldiv
#define μ_διακ ldiv

/* ldiv_t — Δομή αποτελέσματος `ldiv`. */
#define αποτέλεσμα_διαίρεσης_μακρών ldiv_t
#define τύπ_μδιακ ldiv_t

/* llabs — Επιστρέφει απόλυτη τιμή `long long`. */
#define απόλυτο_πολύ_μακρύ llabs
#define μμ_απολ llabs

/* lldiv — Υπολογίζει πηλίκο και υπόλοιπο δύο `long long` μαζί. */
#define διαίρεση_πολύ_μακρών lldiv
#define μμ_διακ lldiv

/* lldiv_t — Δομή αποτελέσματος `lldiv`. */
#define αποτέλεσμα_διαίρεσης_πολύ_μακρών lldiv_t
#define τύπ_μμδιακ lldiv_t

/* aligned_alloc — Δεσμεύει δυναμική μνήμη με ζητούμενη στοίχιση. */
#define δέσμευσε_στοιχισμένα aligned_alloc
#define στοιχδέσμ aligned_alloc

/* calloc — Δεσμεύει μνήμη για πίνακα αντικειμένων και μηδενίζει όλα τα μπάιτ της. */
#define δέσμευσε_μηδενισμένα calloc
#define μηδδέσμ calloc

/* free — Αποδεσμεύει μνήμη που προήλθε από τη δυναμική δέσμευση. */
#define αποδέσμευσε free
#define αποδ free

/* free_aligned_sized — Αποδεσμεύει στοιχισμένη allocation δίνοντας και στοίχιση και μέγεθος. */
#define αποδέσμευσε_στοιχισμένα_με_μέγεθος free_aligned_sized
#define αποδ_στμ free_aligned_sized

/* free_sized — Αποδεσμεύει allocation όταν ο καλών γνωρίζει το αρχικό μέγεθος. */
#define αποδέσμευσε_με_μέγεθος free_sized
#define αποδ_μεγ free_sized

/* malloc — Δεσμεύει ένα τμήμα μνήμης χωρίς να αρχικοποιεί το περιεχόμενό του. */
#define δέσμευσε malloc
#define δέσμ malloc

/* memalignment — Βρίσκει τη μέγιστη στοίχιση που ικανοποιεί η διεύθυνση ενός αντικειμένου. */
#define στοίχιση_μνήμης memalignment
#define στοίχ_μν memalignment

/* realloc — Αλλάζει το μέγεθος υπάρχουσας δυναμικής δέσμευσης. */
#define αναδέσμευσε realloc
#define αναδέσμ realloc

/* _Exit — Τερματίζει αμέσως το πρόγραμμα χωρίς να εκτελέσει τις συναρτήσεις που καταχωρίστηκαν με `atexit`. */
#define άμεση_έξοδος _Exit
#define άμ_έξ _Exit

/* abort — Τερματίζει μη κανονικά τη διεργασία. */
#define ακύρωσε abort
#define ακύρ abort

/* at_quick_exit — Καταχωρίζει συνάρτηση που θα εκτελεστεί από `quick_exit`. */
#define στη_γρήγορη_έξοδο at_quick_exit
#define στην_ταχέξ at_quick_exit

/* atexit — Καταχωρίζει συνάρτηση χωρίς ορίσματα που εκτελείται στον κανονικό τερματισμό. */
#define στην_έξοδο atexit
#define στην_έξ atexit

/* exit — Τερματίζει κανονικά το πρόγραμμα: καλεί καταχωρισμένες συναρτήσεις εξόδου και εκκενώνει/κλείνει ροές. */
#define έξοδος exit
#define έξοδ exit

/* EXIT_FAILURE — Τυπικός κωδικός αποτυχημένου τερματισμού. */
#define αποτυχημένη_έξοδος EXIT_FAILURE
#define έξ_αποτ EXIT_FAILURE

/* EXIT_SUCCESS — Τυπικός κωδικός επιτυχούς τερματισμού. */
#define επιτυχής_έξοδος EXIT_SUCCESS
#define έξ_επιτ EXIT_SUCCESS

/* getenv — Ανακτά συμβολοσειρά μεταβλητής περιβάλλοντος για δοσμένο όνομα, εφόσον υπάρχει. */
#define μεταβλητή_περιβάλλοντος getenv
#define τιμ_περ getenv

/* quick_exit — Τερματίζει το πρόγραμμα αφού εκτελέσει τις συναρτήσεις που καταχωρίστηκαν με `at_quick_exit`. */
#define γρήγορη_έξοδος quick_exit
#define ταχ_έξ quick_exit

/* system — Ζητά από τον διερμηνέα εντολών του συστήματος να εκτελέσει μια εντολή. Με μηδενικό δείκτη ελέγχει αν υπάρχει διαθέσιμος διερμηνέας. */
#define εκτέλεσε_εντολή_συστήματος system
#define εντ_συσ system

/* rand — Παράγει την επόμενη τιμή από ντετερμινιστική ψευδοτυχαία ακολουθία. */
#define τυχαίος rand
#define τυχ rand

/* RAND_MAX — Μέγιστη τιμή που μπορεί να επιστρέψει `rand`. */
#define μέγιστο_τυχαίου RAND_MAX
#define τυχ_μεγ RAND_MAX

/* srand — Ορίζει την αρχική τιμή της ψευδοτυχαίας ακολουθίας που παράγει η `rand`. */
#define όρισε_σπόρο srand
#define σπ_τυχ srand

/* __STDC_VERSION_STDLIB_H__ — Δηλώνει την έκδοση της κεφαλίδας `<stdlib.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_τυπικών_βοηθημάτων __STDC_VERSION_STDLIB_H__
#define έκδ_βοηθ __STDC_VERSION_STDLIB_H__
#define έκδοση_προτύπου_stdlib __STDC_VERSION_STDLIB_H__

#endif /* ELLINIKA_C_ELLINIKA_STDLIB_H */
