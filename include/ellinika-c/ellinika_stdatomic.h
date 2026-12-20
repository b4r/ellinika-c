#ifndef ELLINIKA_C_ELLINIKA_STDATOMIC_H
#define ELLINIKA_C_ELLINIKA_STDATOMIC_H

/* Generated Ελληνικά-C aliases for <stdatomic.h>. */
#include <stdatomic.h>

/* ATOMIC_VAR_INIT — Ιστορικό macro αρχικοποίησης atomic αντικειμένου: διαθέσιμο στην C11, deprecated στην C17 και αφαιρεμένο στην C23. */
#define αρχική_τιμή_ατομικού ATOMIC_VAR_INIT
#define ατ_τιμ ATOMIC_VAR_INIT

/* atomic_bool — Ατομικός τύπος που αντιστοιχεί στον τύπο `bool`. */
#define ατομικός_λογικός atomic_bool
#define ατ_λογικ atomic_bool
#define ατομικό_bool atomic_bool

/* ATOMIC_BOOL_LOCK_FREE — Δηλώνει αν οι atomic πράξεις στον αντίστοιχο boolean τύπο είναι ποτέ/μερικές φορές/πάντα lock-free. */
#define ατομικός_λογικός_χωρίς_κλείδωμα ATOMIC_BOOL_LOCK_FREE
#define ατ_λογ_χκ ATOMIC_BOOL_LOCK_FREE
#define ατομικό_bool_χωρίς_κλείδωμα ATOMIC_BOOL_LOCK_FREE

/* atomic_char — Ατομικός τύπος που αντιστοιχεί στον τύπο `char`. */
#define ατομικός_χαρακτήρας atomic_char
#define ατ_χαρ atomic_char

/* atomic_compare_exchange_strong — Compare-and-exchange που αποτυγχάνει μόνο όταν η σύγκριση αποτύχει. */
#define σύγκρινε_αντάλλαξε_ισχυρά atomic_compare_exchange_strong
#define ατ_συναλ_ισχ atomic_compare_exchange_strong

/* atomic_compare_exchange_strong_explicit — Ισχυρό compare-and-exchange με χωριστό memory order για επιτυχία και αποτυχία. */
#define σύγκρινε_αντάλλαξε_ισχυρά_ρητά atomic_compare_exchange_strong_explicit
#define ατ_συναλ_ισχ_ρ atomic_compare_exchange_strong_explicit

/* atomic_compare_exchange_weak — Compare-and-exchange που επιτρέπεται να αποτύχει spuriously και είναι κατάλληλο για loops. */
#define σύγκρινε_αντάλλαξε_ασθενώς atomic_compare_exchange_weak
#define ατ_συναλ_ασθ atomic_compare_exchange_weak

/* atomic_compare_exchange_weak_explicit — Ασθενές compare-and-exchange, κατάλληλο συχνά για retry loops, με ρητά memory orders. */
#define σύγκρινε_αντάλλαξε_ασθενώς_ρητά atomic_compare_exchange_weak_explicit
#define ατ_συναλ_ασθ_ρ atomic_compare_exchange_weak_explicit

/* atomic_exchange — Αντικαθιστά ατομικά την τιμή και επιστρέφει την προηγούμενη. */
#define αντάλλαξε_ατομικά atomic_exchange
#define ατ_αντλ atomic_exchange

/* atomic_exchange_explicit — Αντικαθιστά ατομικά την τιμή και επιστρέφει την προηγούμενη. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define αντάλλαξε_ατομικά_ρητά atomic_exchange_explicit
#define ατ_αντλ_ρ atomic_exchange_explicit

/* atomic_fetch_add — Προσθέτει ατομικά το όρισμα και επιστρέφει την προηγούμενη τιμή. */
#define ατομική_πρόσθεση atomic_fetch_add
#define ατ_πρόσθ atomic_fetch_add

/* atomic_fetch_add_explicit — Προσθέτει ατομικά το όρισμα και επιστρέφει την προηγούμενη τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define πρόσθεσε_ατομικά_ρητά atomic_fetch_add_explicit
#define ατ_πρόσθ_ρ atomic_fetch_add_explicit

/* atomic_fetch_and — Εφαρμόζει ατομικά ΚΑΙ κατά μπιτ και επιστρέφει την προηγούμενη τιμή. */
#define ατομικό_και_κατά_μπιτ atomic_fetch_and
#define ατ_και atomic_fetch_and
#define ατομικό_και_bit atomic_fetch_and

/* atomic_fetch_and_explicit — Εκτελεί ατομικά την πράξη AND ανά bit και επιστρέφει την προηγούμενη τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define και_ατομικά_ρητά atomic_fetch_and_explicit
#define ατ_και_ρ atomic_fetch_and_explicit

/* atomic_fetch_or — Εφαρμόζει ατομικά Ή κατά μπιτ και επιστρέφει την προηγούμενη τιμή. */
#define ατομικό_ή_κατά_μπιτ atomic_fetch_or
#define ατ_ή atomic_fetch_or
#define ατομικό_ή_bit atomic_fetch_or

/* atomic_fetch_or_explicit — Εκτελεί ατομικά την πράξη OR ανά bit και επιστρέφει την προηγούμενη τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define ή_ατομικά_ρητά atomic_fetch_or_explicit
#define ατ_ή_ρ atomic_fetch_or_explicit

/* atomic_fetch_sub — Αφαιρεί ατομικά το όρισμα και επιστρέφει την προηγούμενη τιμή. */
#define ατομική_αφαίρεση atomic_fetch_sub
#define ατ_αφαίρ atomic_fetch_sub

/* atomic_fetch_sub_explicit — Αφαιρεί ατομικά το όρισμα και επιστρέφει την προηγούμενη τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define αφαίρεσε_ατομικά_ρητά atomic_fetch_sub_explicit
#define ατ_αφαίρ_ρ atomic_fetch_sub_explicit

/* atomic_fetch_xor — Εφαρμόζει ατομικά αποκλειστικό Ή κατά μπιτ και επιστρέφει την προηγούμενη τιμή. */
#define ατομικό_αποκλειστικό_ή_κατά_μπιτ atomic_fetch_xor
#define ατ_αποκλ atomic_fetch_xor
#define ατομικό_αποκλειστικό_ή_bit atomic_fetch_xor

/* atomic_fetch_xor_explicit — Εκτελεί ατομικά την πράξη XOR ανά bit και επιστρέφει την προηγούμενη τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define αποκλειστικό_ή_ατομικά_ρητά atomic_fetch_xor_explicit
#define ατ_αποκλ_ρ atomic_fetch_xor_explicit

/* atomic_flag — Τύπος ατομικής σημαίας με εγγυημένη λειτουργία χωρίς κλείδωμα. */
#define ατομική_σημαία atomic_flag
#define ατ_σημ atomic_flag

/* atomic_flag_clear — Μηδενίζει την ατομική σημαία. */
#define καθάρισε_ατομική_σημαία atomic_flag_clear
#define ατ_καθσ atomic_flag_clear

/* ATOMIC_FLAG_INIT — Initializer για αντικείμενο `atomic_flag`. */
#define αρχικοποίηση_ατομικής_σημαίας ATOMIC_FLAG_INIT
#define ατ_σημ_αρχ ATOMIC_FLAG_INIT

/* atomic_flag_test_and_set — Θέτει την ατομική σημαία και επιστρέφει την προηγούμενη κατάστασή της. */
#define έλεγξε_και_όρισε_σημαία atomic_flag_test_and_set
#define ατ_έλσ atomic_flag_test_and_set

/* atomic_init — Αρχικοποιεί ένα ατομικό αντικείμενο. */
#define αρχικοποίησε_ατομικό atomic_init
#define ατ_αρχ atomic_init

/* atomic_int — Ατομικός τύπος που αντιστοιχεί στον τύπο `int`. */
#define ατομικός_ακέραιος atomic_int
#define ατ_ακ atomic_int

/* ATOMIC_INT_LOCK_FREE — Δηλώνει αν οι atomic πράξεις στον `int`-αντίστοιχο atomic τύπο είναι lock-free. */
#define ατομικός_ακέραιος_χωρίς_κλείδωμα ATOMIC_INT_LOCK_FREE
#define ατ_ακ_χκ ATOMIC_INT_LOCK_FREE

/* atomic_llong — Ατομικός τύπος που αντιστοιχεί στον τύπο `long long`. */
#define ατομικός_πολύ_μακρύς atomic_llong
#define ατ_μμακ atomic_llong

/* atomic_load — Διαβάζει ατομικά την αποθηκευμένη τιμή. */
#define φόρτωσε_ατομικά atomic_load
#define ατ_φόρτ atomic_load

/* atomic_load_explicit — Διαβάζει ατομικά την αποθηκευμένη τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define φόρτωσε_ατομικά_ρητά atomic_load_explicit
#define ατ_φόρτ_ρ atomic_load_explicit

/* atomic_long — Ατομικός τύπος που αντιστοιχεί στον τύπο `long`. */
#define ατομικός_μακρύς atomic_long
#define ατ_μακ atomic_long

/* ATOMIC_POINTER_LOCK_FREE — Δηλώνει αν οι atomic πράξεις σε pointers είναι lock-free. */
#define ατομικός_δείκτης_χωρίς_κλείδωμα ATOMIC_POINTER_LOCK_FREE
#define ατ_δεικ_χκ ATOMIC_POINTER_LOCK_FREE

/* atomic_ptrdiff_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `ptrdiff_t`. */
#define ατομική_διαφορά_δεικτών atomic_ptrdiff_t
#define ατ_τύπ_δδ atomic_ptrdiff_t

/* atomic_signal_fence — Καθορίζει τη σειρά προσπέλασης στη μνήμη μεταξύ ενός νήματος και ενός χειριστή σήματος στο ίδιο νήμα. */
#define φράγμα_μνήμης_σήματος atomic_signal_fence
#define ατ_φρσ atomic_signal_fence

/* atomic_size_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `size_t`. */
#define ατομικό_μέγεθος atomic_size_t
#define ατ_τύπ_μεγ atomic_size_t

/* atomic_store — Αποθηκεύει ατομικά μια νέα τιμή. */
#define αποθήκευσε_ατομικά atomic_store
#define ατ_αποθ atomic_store

/* atomic_store_explicit — Αποθηκεύει ατομικά μια νέα τιμή. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define αποθήκευσε_ατομικά_ρητά atomic_store_explicit
#define ατ_αποθ_ρ atomic_store_explicit

/* atomic_thread_fence — Θέτει φραγμό μνήμης με την επιλεγμένη σειρά προσπέλασης για τον συγχρονισμό νημάτων. */
#define φράγμα_μνήμης_νήματος atomic_thread_fence
#define ατ_φρν atomic_thread_fence

/* atomic_uint — Ατομικός τύπος που αντιστοιχεί στον τύπο `unsigned int`. */
#define ατομικός_απρόσημος_ακέραιος atomic_uint
#define ατ_αακ atomic_uint

/* atomic_ullong — Ατομικός τύπος που αντιστοιχεί στον τύπο `unsigned long long`. */
#define ατομικός_απρόσημος_πολύ_μακρύς atomic_ullong
#define ατ_αμμακ atomic_ullong

/* atomic_ulong — Ατομικός τύπος που αντιστοιχεί στον τύπο `unsigned long`. */
#define ατομικός_απρόσημος_μακρύς atomic_ulong
#define ατ_αμακ atomic_ulong

/* memory_order — Enum/type που περιγράφει ordering constraints ατομικών πράξεων. */
#define σειρά_μνήμης memory_order
#define σειρ_μν memory_order

/* memory_order_acq_rel — Διάταξη μνήμης απόκτησης και αποδέσμευσης. */
#define σειρά_απόκτησης_απελευθέρωσης memory_order_acq_rel
#define σειρ_απκ_απλ memory_order_acq_rel

/* memory_order_acquire — Διάταξη μνήμης απόκτησης. */
#define σειρά_απόκτησης memory_order_acquire
#define σειρ_απκ memory_order_acquire

/* memory_order_consume — Memory ordering που εκφράζει dependency-ordered consumption. */
#define σειρά_μνήμης_κατανάλωσης memory_order_consume
#define σειρ_κατ memory_order_consume

/* memory_order_relaxed — Εξασφαλίζει την ατομικότητα της πράξης χωρίς να επιβάλλει από μόνη της συγχρονισμό μεταξύ νημάτων. */
#define σειρά_χαλαρή memory_order_relaxed
#define σειρ_χαλ memory_order_relaxed

/* memory_order_release — Διάταξη μνήμης αποδέσμευσης. */
#define σειρά_απελευθέρωσης memory_order_release
#define σειρ_απλ memory_order_release

/* memory_order_seq_cst — Σειριακά συνεπής διάταξη μνήμης. */
#define σειρά_διαδοχικής_συνέπειας memory_order_seq_cst
#define σειρ_διαδ memory_order_seq_cst

/* __STDC_VERSION_STDATOMIC_H__ — Δηλώνει την έκδοση της κεφαλίδας `<stdatomic.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_ατομικών_πράξεων __STDC_VERSION_STDATOMIC_H__
#define έκδ_ατ __STDC_VERSION_STDATOMIC_H__
#define έκδοση_προτύπου_stdatomic __STDC_VERSION_STDATOMIC_H__

/* ATOMIC_CHAR_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_χαρακτήρας_χωρίς_κλείδωμα ATOMIC_CHAR_LOCK_FREE
#define ατ_χαρ_χκ ATOMIC_CHAR_LOCK_FREE

/* ATOMIC_CHAR8_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char8_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_χαρακτήρας8_χωρίς_κλείδωμα ATOMIC_CHAR8_T_LOCK_FREE
#define ατ_χαρ8_χκ ATOMIC_CHAR8_T_LOCK_FREE
#define ατομικός_char8_χωρίς_κλείδωμα ATOMIC_CHAR8_T_LOCK_FREE

/* ATOMIC_CHAR16_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char16_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_χαρακτήρας16_χωρίς_κλείδωμα ATOMIC_CHAR16_T_LOCK_FREE
#define ατ_χαρ16_χκ ATOMIC_CHAR16_T_LOCK_FREE
#define ατομικός_char16_χωρίς_κλείδωμα ATOMIC_CHAR16_T_LOCK_FREE

/* ATOMIC_CHAR32_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char32_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_χαρακτήρας32_χωρίς_κλείδωμα ATOMIC_CHAR32_T_LOCK_FREE
#define ατ_χαρ32_χκ ATOMIC_CHAR32_T_LOCK_FREE
#define ατομικός_char32_χωρίς_κλείδωμα ATOMIC_CHAR32_T_LOCK_FREE

/* ATOMIC_WCHAR_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για wchar_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_ευρύς_χαρακτήρας_χωρίς_κλείδωμα ATOMIC_WCHAR_T_LOCK_FREE
#define ατ_εχαρ_χκ ATOMIC_WCHAR_T_LOCK_FREE

/* ATOMIC_SHORT_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για short είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_βραχύς_χωρίς_κλείδωμα ATOMIC_SHORT_LOCK_FREE
#define ατ_βρ_χκ ATOMIC_SHORT_LOCK_FREE

/* ATOMIC_LONG_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για long είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_μακρύς_χωρίς_κλείδωμα ATOMIC_LONG_LOCK_FREE
#define ατ_μακ_χκ ATOMIC_LONG_LOCK_FREE

/* ATOMIC_LLONG_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για long long είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_πολύ_μακρύς_χωρίς_κλείδωμα ATOMIC_LLONG_LOCK_FREE
#define ατ_μμακ_χκ ATOMIC_LLONG_LOCK_FREE

/* atomic_schar — Ατομικός τύπος που αντιστοιχεί στον τύπο `signed char`. */
#define ατομικός_προσημασμένος_χαρακτήρας atomic_schar
#define ατ_πχαρ atomic_schar

/* atomic_uchar — Ατομικός τύπος που αντιστοιχεί στον τύπο `unsigned char`. */
#define ατομικός_απρόσημος_χαρακτήρας atomic_uchar
#define ατ_αχαρ atomic_uchar

/* atomic_short — Ατομικός τύπος που αντιστοιχεί στον τύπο `short`. */
#define ατομικός_βραχύς atomic_short
#define ατ_βρ atomic_short

/* atomic_ushort — Ατομικός τύπος που αντιστοιχεί στον τύπο `unsigned short`. */
#define ατομικός_απρόσημος_βραχύς atomic_ushort
#define ατ_αβρ atomic_ushort

/* atomic_char8_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `char8_t`. */
#define ατομικός_χαρακτήρας8 atomic_char8_t
#define ατ_χαρ8 atomic_char8_t
#define ατομικός_char8 atomic_char8_t

/* atomic_char16_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `char16_t`. */
#define ατομικός_χαρακτήρας16 atomic_char16_t
#define ατ_χαρ16 atomic_char16_t
#define ατομικός_char16 atomic_char16_t

/* atomic_char32_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `char32_t`. */
#define ατομικός_χαρακτήρας32 atomic_char32_t
#define ατ_χαρ32 atomic_char32_t
#define ατομικός_char32 atomic_char32_t

/* atomic_wchar_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `wchar_t`. */
#define ατομικός_ευρύς_χαρακτήρας atomic_wchar_t
#define ατ_εχαρ atomic_wchar_t

/* atomic_int_least8_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_least8_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_8 atomic_int_least8_t
#define ατ_τακ8 atomic_int_least8_t

/* atomic_uint_least8_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_least8_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_8 atomic_uint_least8_t
#define ατ_ταακ8 atomic_uint_least8_t

/* atomic_int_least16_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_least16_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_16 atomic_int_least16_t
#define ατ_τακ16 atomic_int_least16_t

/* atomic_uint_least16_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_least16_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_16 atomic_uint_least16_t
#define ατ_ταακ16 atomic_uint_least16_t

/* atomic_int_least32_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_least32_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_32 atomic_int_least32_t
#define ατ_τακ32 atomic_int_least32_t

/* atomic_uint_least32_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_least32_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_32 atomic_uint_least32_t
#define ατ_ταακ32 atomic_uint_least32_t

/* atomic_int_least64_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_least64_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_64 atomic_int_least64_t
#define ατ_τακ64 atomic_int_least64_t

/* atomic_uint_least64_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_least64_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_64 atomic_uint_least64_t
#define ατ_ταακ64 atomic_uint_least64_t

/* atomic_int_fast8_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_fast8_t`. */
#define ατομικός_γρήγορος_ακέραιος_8 atomic_int_fast8_t
#define ατ_γακ8 atomic_int_fast8_t

/* atomic_uint_fast8_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_fast8_t`. */
#define ατομικός_απρόσημος_γρήγορος_8 atomic_uint_fast8_t
#define ατ_γαακ8 atomic_uint_fast8_t

/* atomic_int_fast16_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_fast16_t`. */
#define ατομικός_γρήγορος_ακέραιος_16 atomic_int_fast16_t
#define ατ_γακ16 atomic_int_fast16_t

/* atomic_uint_fast16_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_fast16_t`. */
#define ατομικός_απρόσημος_γρήγορος_16 atomic_uint_fast16_t
#define ατ_γαακ16 atomic_uint_fast16_t

/* atomic_int_fast32_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_fast32_t`. */
#define ατομικός_γρήγορος_ακέραιος_32 atomic_int_fast32_t
#define ατ_γακ32 atomic_int_fast32_t

/* atomic_uint_fast32_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_fast32_t`. */
#define ατομικός_απρόσημος_γρήγορος_32 atomic_uint_fast32_t
#define ατ_γαακ32 atomic_uint_fast32_t

/* atomic_int_fast64_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `int_fast64_t`. */
#define ατομικός_γρήγορος_ακέραιος_64 atomic_int_fast64_t
#define ατ_γακ64 atomic_int_fast64_t

/* atomic_uint_fast64_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uint_fast64_t`. */
#define ατομικός_απρόσημος_γρήγορος_64 atomic_uint_fast64_t
#define ατ_γαακ64 atomic_uint_fast64_t

/* atomic_intptr_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `intptr_t`. */
#define ατομικός_ακέραιος_δείκτη atomic_intptr_t
#define ατ_ακδ atomic_intptr_t

/* atomic_uintptr_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uintptr_t`. */
#define ατομικός_απρόσημος_ακέραιος_δείκτη atomic_uintptr_t
#define ατ_αακδ atomic_uintptr_t

/* atomic_intmax_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `intmax_t`. */
#define ατομικός_μέγιστος_ακέραιος atomic_intmax_t
#define ατ_ακμεγ atomic_intmax_t

/* atomic_uintmax_t — Ατομικός τύπος που αντιστοιχεί στον τύπο `uintmax_t`. */
#define ατομικός_μέγιστος_απρόσημος_ακέραιος atomic_uintmax_t
#define ατ_αακμεγ atomic_uintmax_t

/* atomic_is_lock_free — Ελέγχει αν οι πράξεις σε συγκεκριμένο ατομικό αντικείμενο εκτελούνται χωρίς κλείδωμα. */
#define είναι_ατομικό_χωρίς_κλείδωμα atomic_is_lock_free
#define ατ_άκλ atomic_is_lock_free

/* kill_dependency — Διακόπτει dependency chain που σχετίζεται με `memory_order_consume`. */
#define κατάργησε_εξάρτηση_μνήμης kill_dependency
#define κόψ_εξ kill_dependency

/* atomic_flag_test_and_set_explicit — Θέτει την ατομική σημαία και επιστρέφει την προηγούμενη κατάστασή της. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define έλεγξε_και_όρισε_σημαία_ρητά atomic_flag_test_and_set_explicit
#define ατ_έλσ_ρ atomic_flag_test_and_set_explicit

/* atomic_flag_clear_explicit — Μηδενίζει την ατομική σημαία. Ο καλών καθορίζει τη σειρά προσπέλασης στη μνήμη. */
#define καθάρισε_ατομική_σημαία_ρητά atomic_flag_clear_explicit
#define ατ_καθσ_ρ atomic_flag_clear_explicit

#endif /* ELLINIKA_C_ELLINIKA_STDATOMIC_H */
