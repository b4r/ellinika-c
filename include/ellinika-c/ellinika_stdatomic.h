#ifndef ELLINIKA_C_ELLINIKA_STDATOMIC_H
#define ELLINIKA_C_ELLINIKA_STDATOMIC_H

/* Generated Ελληνικά-C aliases for <stdatomic.h>. */
#include <stdatomic.h>

/* ATOMIC_VAR_INIT — Ιστορικό macro αρχικοποίησης atomic αντικειμένου: διαθέσιμο στην C11, deprecated στην C17 και αφαιρεμένο στην C23. */
#define αρχική_τιμή_ατομικού ATOMIC_VAR_INIT
#define ατ_τιμ ATOMIC_VAR_INIT

/* atomic_bool — Προκαθορισμένος atomic typedef αντίστοιχος του `bool` όπου εφαρμόζεται. */
#define ατομικό_bool atomic_bool

/* ATOMIC_BOOL_LOCK_FREE — Δηλώνει αν οι atomic πράξεις στον αντίστοιχο boolean τύπο είναι ποτέ/μερικές φορές/πάντα lock-free. */
#define ατομικό_bool_χωρίς_κλείδωμα ATOMIC_BOOL_LOCK_FREE

/* atomic_char — Προκαθορισμένος atomic typedef αντίστοιχος του `char` όπου εφαρμόζεται. */
#define ατομικός_χαρακτήρας atomic_char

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

/* atomic_exchange — Αντικαθιστά atomic value και επιστρέφει την προηγούμενη. */
#define αντάλλαξε_ατομικά atomic_exchange
#define ατ_αντλ atomic_exchange

/* atomic_exchange_explicit — Αντικαθιστά ατομικά την τιμή και επιστρέφει την παλιά, με ρητό memory order. */
#define αντάλλαξε_ατομικά_ρητά atomic_exchange_explicit
#define ατ_αντλ_ρ atomic_exchange_explicit

/* atomic_fetch_add — Προσθέτει και επιστρέφει την προηγούμενη atomic τιμή. */
#define ατομική_πρόσθεση atomic_fetch_add
#define ατ_πρόσθ atomic_fetch_add

/* atomic_fetch_add_explicit — Ατομικό fetch-and-add με ρητό memory order. */
#define πρόσθεσε_ατομικά_ρητά atomic_fetch_add_explicit
#define ατ_πρόσθ_ρ atomic_fetch_add_explicit

/* atomic_fetch_and — Εκτελεί atomic bitwise AND. */
#define ατομικό_και_bit atomic_fetch_and
#define ατ_και atomic_fetch_and

/* atomic_fetch_and_explicit — Ατομικό bitwise AND με ρητό memory order. */
#define και_ατομικά_ρητά atomic_fetch_and_explicit
#define ατ_και_ρ atomic_fetch_and_explicit

/* atomic_fetch_or — Εκτελεί atomic bitwise OR. */
#define ατομικό_ή_bit atomic_fetch_or
#define ατ_ή atomic_fetch_or

/* atomic_fetch_or_explicit — Ατομικό bitwise OR με ρητό memory order. */
#define ή_ατομικά_ρητά atomic_fetch_or_explicit
#define ατ_ή_ρ atomic_fetch_or_explicit

/* atomic_fetch_sub — Αφαιρεί και επιστρέφει την προηγούμενη atomic τιμή. */
#define ατομική_αφαίρεση atomic_fetch_sub
#define ατ_αφαίρ atomic_fetch_sub

/* atomic_fetch_sub_explicit — Ατομικό fetch-and-subtract με ρητό memory order. */
#define αφαίρεσε_ατομικά_ρητά atomic_fetch_sub_explicit
#define ατ_αφαίρ_ρ atomic_fetch_sub_explicit

/* atomic_fetch_xor — Εκτελεί atomic bitwise XOR. */
#define ατομικό_αποκλειστικό_ή_bit atomic_fetch_xor
#define ατ_αποκλ atomic_fetch_xor

/* atomic_fetch_xor_explicit — Ατομικό bitwise XOR με ρητό memory order. */
#define αποκλειστικό_ή_ατομικά_ρητά atomic_fetch_xor_explicit
#define ατ_αποκλ_ρ atomic_fetch_xor_explicit

/* atomic_flag — Ειδικός lock-free atomic flag type. */
#define ατομική_σημαία atomic_flag

/* atomic_flag_clear — Καθαρίζει atomic flag. */
#define καθάρισε_ατομική_σημαία atomic_flag_clear
#define ατ_καθσ atomic_flag_clear

/* ATOMIC_FLAG_INIT — Initializer για αντικείμενο `atomic_flag`. */
#define αρχικοποίηση_ατομικής_σημαίας ATOMIC_FLAG_INIT

/* atomic_flag_test_and_set — Θέτει atomic flag και επιστρέφει την προηγούμενη κατάσταση. */
#define έλεγξε_και_όρισε_σημαία atomic_flag_test_and_set
#define ατ_έλσ atomic_flag_test_and_set

/* atomic_init — Αρχικοποιεί atomic object. */
#define αρχικοποίησε_ατομικό atomic_init
#define ατ_αρχ atomic_init

/* atomic_int — Προκαθορισμένος atomic typedef αντίστοιχος του `int` όπου εφαρμόζεται. */
#define ατομικός_ακέραιος atomic_int

/* ATOMIC_INT_LOCK_FREE — Δηλώνει αν οι atomic πράξεις στον `int`-αντίστοιχο atomic τύπο είναι lock-free. */
#define ατομικός_ακέραιος_χωρίς_κλείδωμα ATOMIC_INT_LOCK_FREE

/* atomic_llong — Προκαθορισμένος atomic typedef αντίστοιχος του `llong` όπου εφαρμόζεται. */
#define ατομικός_πολύ_μακρύς atomic_llong

/* atomic_load — Διαβάζει atomic object. */
#define φόρτωσε_ατομικά atomic_load
#define ατ_φόρτ atomic_load

/* atomic_load_explicit — Ατομική φόρτωση με ρητά επιλεγμένο memory order. */
#define φόρτωσε_ατομικά_ρητά atomic_load_explicit
#define ατ_φόρτ_ρ atomic_load_explicit

/* atomic_long — Προκαθορισμένος atomic typedef αντίστοιχος του `long` όπου εφαρμόζεται. */
#define ατομικός_μακρύς atomic_long

/* ATOMIC_POINTER_LOCK_FREE — Δηλώνει αν οι atomic πράξεις σε pointers είναι lock-free. */
#define ατομικός_δείκτης_χωρίς_κλείδωμα ATOMIC_POINTER_LOCK_FREE

/* atomic_ptrdiff_t — Προκαθορισμένος atomic typedef αντίστοιχος του `ptrdiff_t` όπου εφαρμόζεται. */
#define ατομική_διαφορά_δεικτών atomic_ptrdiff_t

/* atomic_signal_fence — Compiler/abstract-machine fence μεταξύ thread και signal handler. */
#define φράγμα_μνήμης_σήματος atomic_signal_fence
#define ατ_φρσ atomic_signal_fence

/* atomic_size_t — Προκαθορισμένος atomic typedef αντίστοιχος του `size_t` όπου εφαρμόζεται. */
#define ατομικό_μέγεθος atomic_size_t

/* atomic_store — Γράφει atomic object. */
#define αποθήκευσε_ατομικά atomic_store
#define ατ_αποθ atomic_store

/* atomic_store_explicit — Ατομική αποθήκευση με ρητά επιλεγμένο memory order. */
#define αποθήκευσε_ατομικά_ρητά atomic_store_explicit
#define ατ_αποθ_ρ atomic_store_explicit

/* atomic_thread_fence — Εκτελεί thread fence με επιλεγμένο memory ordering. */
#define φράγμα_μνήμης_νήματος atomic_thread_fence
#define ατ_φρν atomic_thread_fence

/* atomic_uint — Προκαθορισμένος atomic typedef αντίστοιχος του `uint` όπου εφαρμόζεται. */
#define ατομικός_απρόσημος_ακέραιος atomic_uint

/* atomic_ullong — Προκαθορισμένος atomic typedef αντίστοιχος του `ullong` όπου εφαρμόζεται. */
#define ατομικός_απρόσημος_πολύ_μακρύς atomic_ullong

/* atomic_ulong — Προκαθορισμένος atomic typedef αντίστοιχος του `ulong` όπου εφαρμόζεται. */
#define ατομικός_απρόσημος_μακρύς atomic_ulong

/* memory_order — Enum/type που περιγράφει ordering constraints ατομικών πράξεων. */
#define σειρά_μνήμης memory_order

/* memory_order_acq_rel — Διάταξη μνήμης απόκτησης και αποδέσμευσης. */
#define σειρά_απόκτησης_απελευθέρωσης memory_order_acq_rel

/* memory_order_acquire — Διάταξη μνήμης απόκτησης. */
#define σειρά_απόκτησης memory_order_acquire

/* memory_order_consume — Memory ordering που εκφράζει dependency-ordered consumption. */
#define σειρά_μνήμης_κατανάλωσης memory_order_consume

/* memory_order_relaxed — Relaxed atomic ordering χωρίς inter-thread synchronization beyond atomicity. */
#define σειρά_χαλαρή memory_order_relaxed

/* memory_order_release — Διάταξη μνήμης αποδέσμευσης. */
#define σειρά_απελευθέρωσης memory_order_release

/* memory_order_seq_cst — Σειριακά συνεπής διάταξη μνήμης. */
#define σειρά_διαδοχικής_συνέπειας memory_order_seq_cst

/* __STDC_VERSION_STDATOMIC_H__ — Δηλώνει την έκδοση C23 της διεπαφής <stdatomic.h> όταν το header την υποστηρίζει. */
#define έκδοση_προτύπου_stdatomic __STDC_VERSION_STDATOMIC_H__

/* ATOMIC_CHAR_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_χαρακτήρας_χωρίς_κλείδωμα ATOMIC_CHAR_LOCK_FREE

/* ATOMIC_CHAR8_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char8_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_char8_χωρίς_κλείδωμα ATOMIC_CHAR8_T_LOCK_FREE

/* ATOMIC_CHAR16_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char16_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_char16_χωρίς_κλείδωμα ATOMIC_CHAR16_T_LOCK_FREE

/* ATOMIC_CHAR32_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για char32_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_char32_χωρίς_κλείδωμα ATOMIC_CHAR32_T_LOCK_FREE

/* ATOMIC_WCHAR_T_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για wchar_t είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_ευρύς_χαρακτήρας_χωρίς_κλείδωμα ATOMIC_WCHAR_T_LOCK_FREE

/* ATOMIC_SHORT_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για short είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_βραχύς_χωρίς_κλείδωμα ATOMIC_SHORT_LOCK_FREE

/* ATOMIC_LONG_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για long είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_μακρύς_χωρίς_κλείδωμα ATOMIC_LONG_LOCK_FREE

/* ATOMIC_LLONG_LOCK_FREE — Δηλώνει αν οι ατομικές πράξεις για long long είναι πάντα/μερικές φορές/ποτέ lock-free. */
#define ατομικός_πολύ_μακρύς_χωρίς_κλείδωμα ATOMIC_LLONG_LOCK_FREE

/* atomic_schar — Convenience typedef για ατομικό `signed char`. */
#define ατομικός_προσημασμένος_χαρακτήρας atomic_schar

/* atomic_uchar — Convenience typedef για ατομικό `unsigned char`. */
#define ατομικός_απρόσημος_χαρακτήρας atomic_uchar

/* atomic_short — Convenience typedef για ατομικό `short`. */
#define ατομικός_βραχύς atomic_short

/* atomic_ushort — Convenience typedef για ατομικό `unsigned short`. */
#define ατομικός_απρόσημος_βραχύς atomic_ushort

/* atomic_char8_t — Convenience typedef για ατομικό `char8_t`. */
#define ατομικός_char8 atomic_char8_t

/* atomic_char16_t — Convenience typedef για ατομικό `char16_t`. */
#define ατομικός_char16 atomic_char16_t

/* atomic_char32_t — Convenience typedef για ατομικό `char32_t`. */
#define ατομικός_char32 atomic_char32_t

/* atomic_wchar_t — Convenience typedef για ατομικό `wchar_t`. */
#define ατομικός_ευρύς_χαρακτήρας atomic_wchar_t

/* atomic_int_least8_t — Ατομικός typedef για `int_least8_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_8 atomic_int_least8_t

/* atomic_uint_least8_t — Ατομικός typedef για `uint_least8_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_8 atomic_uint_least8_t

/* atomic_int_least16_t — Ατομικός typedef για `int_least16_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_16 atomic_int_least16_t

/* atomic_uint_least16_t — Ατομικός typedef για `uint_least16_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_16 atomic_uint_least16_t

/* atomic_int_least32_t — Ατομικός typedef για `int_least32_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_32 atomic_int_least32_t

/* atomic_uint_least32_t — Ατομικός typedef για `uint_least32_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_32 atomic_uint_least32_t

/* atomic_int_least64_t — Ατομικός typedef για `int_least64_t`. */
#define ατομικός_ακέραιος_τουλάχιστον_64 atomic_int_least64_t

/* atomic_uint_least64_t — Ατομικός typedef για `uint_least64_t`. */
#define ατομικός_απρόσημος_τουλάχιστον_64 atomic_uint_least64_t

/* atomic_int_fast8_t — Ατομικός typedef για `int_fast8_t`. */
#define ατομικός_γρήγορος_ακέραιος_8 atomic_int_fast8_t

/* atomic_uint_fast8_t — Ατομικός typedef για `uint_fast8_t`. */
#define ατομικός_απρόσημος_γρήγορος_8 atomic_uint_fast8_t

/* atomic_int_fast16_t — Ατομικός typedef για `int_fast16_t`. */
#define ατομικός_γρήγορος_ακέραιος_16 atomic_int_fast16_t

/* atomic_uint_fast16_t — Ατομικός typedef για `uint_fast16_t`. */
#define ατομικός_απρόσημος_γρήγορος_16 atomic_uint_fast16_t

/* atomic_int_fast32_t — Ατομικός typedef για `int_fast32_t`. */
#define ατομικός_γρήγορος_ακέραιος_32 atomic_int_fast32_t

/* atomic_uint_fast32_t — Ατομικός typedef για `uint_fast32_t`. */
#define ατομικός_απρόσημος_γρήγορος_32 atomic_uint_fast32_t

/* atomic_int_fast64_t — Ατομικός typedef για `int_fast64_t`. */
#define ατομικός_γρήγορος_ακέραιος_64 atomic_int_fast64_t

/* atomic_uint_fast64_t — Ατομικός typedef για `uint_fast64_t`. */
#define ατομικός_απρόσημος_γρήγορος_64 atomic_uint_fast64_t

/* atomic_intptr_t — Ατομικός typedef για `intptr_t`. */
#define ατομικός_ακέραιος_δείκτη atomic_intptr_t

/* atomic_uintptr_t — Ατομικός typedef για `uintptr_t`. */
#define ατομικός_απρόσημος_ακέραιος_δείκτη atomic_uintptr_t

/* atomic_intmax_t — Ατομικός typedef για `intmax_t`. */
#define ατομικός_μέγιστος_ακέραιος atomic_intmax_t

/* atomic_uintmax_t — Ατομικός typedef για `uintmax_t`. */
#define ατομικός_μέγιστος_απρόσημος_ακέραιος atomic_uintmax_t

/* atomic_is_lock_free — Ελέγχει αν οι πράξεις για συγκεκριμένο atomic object είναι lock-free. */
#define είναι_ατομικό_χωρίς_κλείδωμα atomic_is_lock_free
#define ατ_άκλ atomic_is_lock_free

/* kill_dependency — Διακόπτει dependency chain που σχετίζεται με `memory_order_consume`. */
#define κατάργησε_εξάρτηση_μνήμης kill_dependency
#define κόψ_εξ kill_dependency

/* atomic_flag_test_and_set_explicit — Θέτει atomic flag σε true και επιστρέφει την προηγούμενη τιμή, με ρητή memory ordering. */
#define έλεγξε_και_όρισε_σημαία_ρητά atomic_flag_test_and_set_explicit
#define ατ_έλσ_ρ atomic_flag_test_and_set_explicit

/* atomic_flag_clear_explicit — Καθαρίζει atomic flag με ρητή memory ordering. */
#define καθάρισε_ατομική_σημαία_ρητά atomic_flag_clear_explicit
#define ατ_καθσ_ρ atomic_flag_clear_explicit

#endif /* ELLINIKA_C_ELLINIKA_STDATOMIC_H */
