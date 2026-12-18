#ifndef ELLINIKA_C_ELLINIKA_STDBIT_H
#define ELLINIKA_C_ELLINIKA_STDBIT_H

/* Generated Ελληνικά-C aliases for <stdbit.h>. */
#include <stdbit.h>

/* stdc_bit_ceil — Βρίσκει τη μικρότερη δύναμη του δύο τουλάχιστον ίση με την είσοδο· επιστρέφει μηδέν αν δεν χωρά στον τύπο. */
#define δύναμη_δύο_πάνω stdc_bit_ceil
#define δυφ_άνω stdc_bit_ceil

/* stdc_bit_floor — Μεγαλύτερη δύναμη του δύο που δεν υπερβαίνει την τιμή. */
#define δύναμη_δύο_κάτω stdc_bit_floor
#define δυφ_κάτω stdc_bit_floor

/* stdc_bit_width — Υπολογίζει ελάχιστο bit width που απαιτείται για unsigned value. */
#define πλάτος_bit stdc_bit_width
#define δυφ_πλ stdc_bit_width

/* stdc_count_ones — Μετρά όλα τα one bits (population count). */
#define πλήθος_μονάδων_bit stdc_count_ones
#define πλήθ1 stdc_count_ones

/* stdc_count_zeros — Μετρά όλα τα zero bits της τιμής. */
#define πλήθος_μηδενικών_bit stdc_count_zeros
#define πλήθ0 stdc_count_zeros

/* stdc_first_leading_one — Εντοπίζει θέση του πρώτου one bit από το σημαντικό άκρο. */
#define πρώτη_αρχική_μονάδα_bit stdc_first_leading_one
#define πρώτη1_αρ stdc_first_leading_one

/* stdc_first_leading_zero — Εντοπίζει θέση του πρώτου zero bit από το σημαντικό άκρο. */
#define πρώτο_αρχικό_μηδενικό_bit stdc_first_leading_zero
#define πρώτο0_αρ stdc_first_leading_zero

/* stdc_first_trailing_one — Εντοπίζει θέση του πρώτου one bit από το χαμηλό άκρο. */
#define πρώτη_τελική_μονάδα_bit stdc_first_trailing_one
#define πρώτη1_δεξ stdc_first_trailing_one

/* stdc_first_trailing_zero — Εντοπίζει θέση του πρώτου zero bit από το χαμηλό άκρο. */
#define πρώτο_τελικό_μηδενικό_bit stdc_first_trailing_zero
#define πρώτο0_δεξ stdc_first_trailing_zero

/* stdc_has_single_bit — Ελέγχει αν η τιμή έχει ακριβώς ένα bit ίσο με 1. */
#define έχει_ένα_bit stdc_has_single_bit
#define ένα_δυφ stdc_has_single_bit

/* stdc_leading_ones — Μετρά συνεχόμενα one bits από το πιο σημαντικό άκρο. */
#define αρχικές_μονάδες_bit stdc_leading_ones
#define αρχ1 stdc_leading_ones

/* stdc_leading_zeros — Μετρά συνεχόμενα zero bits από το πιο σημαντικό άκρο. */
#define αρχικά_μηδενικά_bit stdc_leading_zeros
#define αρχ0 stdc_leading_zeros

/* stdc_trailing_ones — Μετρά συνεχόμενα one bits από το λιγότερο σημαντικό άκρο. */
#define τελικές_μονάδες_bit stdc_trailing_ones
#define τελ1 stdc_trailing_ones

/* stdc_trailing_zeros — Μετρά συνεχόμενα zero bits από το λιγότερο σημαντικό άκρο. */
#define τελικά_μηδενικά_bit stdc_trailing_zeros
#define τελ0 stdc_trailing_zeros

/* __STDC_VERSION_STDBIT_H__ — Δηλώνει την έκδοση C23 της διεπαφής <stdbit.h> όταν το header την υποστηρίζει. */
#define έκδοση_προτύπου_stdbit __STDC_VERSION_STDBIT_H__

/* __STDC_ENDIAN_LITTLE__ — Σταθερά που αντιπροσωπεύει little-endian σειρά byte. */
#define σειρά_byte_χαμηλού_πρώτα __STDC_ENDIAN_LITTLE__

/* __STDC_ENDIAN_BIG__ — Σταθερά που αντιπροσωπεύει big-endian σειρά byte. */
#define σειρά_byte_υψηλού_πρώτα __STDC_ENDIAN_BIG__

/* __STDC_ENDIAN_NATIVE__ — Δηλώνει την εγγενή σειρά byte των scalar τύπων της υλοποίησης. */
#define σειρά_byte_εγγενούς_συστήματος __STDC_ENDIAN_NATIVE__

/* stdc_rotate_left — Περιστρέφει τα bit της unsigned τιμής προς τα αριστερά. */
#define περιστροφή_bit_αριστερά stdc_rotate_left
#define περ_αρ stdc_rotate_left

/* stdc_rotate_right — Περιστρέφει τα bit της unsigned τιμής προς τα δεξιά. */
#define περιστροφή_bit_δεξιά stdc_rotate_right
#define περ_δεξ stdc_rotate_right

/* stdc_leading_zeros_uc — Μετρά συνεχόμενα μηδενικά από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define αρχικά_μηδενικά_bit_απρόσημου_χαρακτήρα stdc_leading_zeros_uc
#define αρχ0_χ stdc_leading_zeros_uc

/* stdc_leading_zeros_us — Μετρά συνεχόμενα μηδενικά από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define αρχικά_μηδενικά_bit_απρόσημου_βραχέος stdc_leading_zeros_us
#define αρχ0_β stdc_leading_zeros_us

/* stdc_leading_zeros_ui — Μετρά συνεχόμενα μηδενικά από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define αρχικά_μηδενικά_bit_απρόσημου_ακεραίου stdc_leading_zeros_ui
#define αρχ0_ακ stdc_leading_zeros_ui

/* stdc_leading_zeros_ul — Μετρά συνεχόμενα μηδενικά από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define αρχικά_μηδενικά_bit_απρόσημου_μακρού stdc_leading_zeros_ul
#define αρχ0_μ stdc_leading_zeros_ul

/* stdc_leading_zeros_ull — Μετρά συνεχόμενα μηδενικά από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define αρχικά_μηδενικά_bit_απρόσημου_πολύ_μακρού stdc_leading_zeros_ull
#define αρχ0_μμ stdc_leading_zeros_ull

/* stdc_leading_ones_uc — Μετρά συνεχόμενες μονάδες από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define αρχικές_μονάδες_bit_απρόσημου_χαρακτήρα stdc_leading_ones_uc
#define αρχ1_χ stdc_leading_ones_uc

/* stdc_leading_ones_us — Μετρά συνεχόμενες μονάδες από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define αρχικές_μονάδες_bit_απρόσημου_βραχέος stdc_leading_ones_us
#define αρχ1_β stdc_leading_ones_us

/* stdc_leading_ones_ui — Μετρά συνεχόμενες μονάδες από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define αρχικές_μονάδες_bit_απρόσημου_ακεραίου stdc_leading_ones_ui
#define αρχ1_ακ stdc_leading_ones_ui

/* stdc_leading_ones_ul — Μετρά συνεχόμενες μονάδες από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define αρχικές_μονάδες_bit_απρόσημου_μακρού stdc_leading_ones_ul
#define αρχ1_μ stdc_leading_ones_ul

/* stdc_leading_ones_ull — Μετρά συνεχόμενες μονάδες από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define αρχικές_μονάδες_bit_απρόσημου_πολύ_μακρού stdc_leading_ones_ull
#define αρχ1_μμ stdc_leading_ones_ull

/* stdc_trailing_zeros_uc — Μετρά συνεχόμενα μηδενικά από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define τελικά_μηδενικά_bit_απρόσημου_χαρακτήρα stdc_trailing_zeros_uc
#define τελ0_χ stdc_trailing_zeros_uc

/* stdc_trailing_zeros_us — Μετρά συνεχόμενα μηδενικά από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define τελικά_μηδενικά_bit_απρόσημου_βραχέος stdc_trailing_zeros_us
#define τελ0_β stdc_trailing_zeros_us

/* stdc_trailing_zeros_ui — Μετρά συνεχόμενα μηδενικά από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define τελικά_μηδενικά_bit_απρόσημου_ακεραίου stdc_trailing_zeros_ui
#define τελ0_ακ stdc_trailing_zeros_ui

/* stdc_trailing_zeros_ul — Μετρά συνεχόμενα μηδενικά από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define τελικά_μηδενικά_bit_απρόσημου_μακρού stdc_trailing_zeros_ul
#define τελ0_μ stdc_trailing_zeros_ul

/* stdc_trailing_zeros_ull — Μετρά συνεχόμενα μηδενικά από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define τελικά_μηδενικά_bit_απρόσημου_πολύ_μακρού stdc_trailing_zeros_ull
#define τελ0_μμ stdc_trailing_zeros_ull

/* stdc_trailing_ones_uc — Μετρά συνεχόμενες μονάδες από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define τελικές_μονάδες_bit_απρόσημου_χαρακτήρα stdc_trailing_ones_uc
#define τελ1_χ stdc_trailing_ones_uc

/* stdc_trailing_ones_us — Μετρά συνεχόμενες μονάδες από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define τελικές_μονάδες_bit_απρόσημου_βραχέος stdc_trailing_ones_us
#define τελ1_β stdc_trailing_ones_us

/* stdc_trailing_ones_ui — Μετρά συνεχόμενες μονάδες από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define τελικές_μονάδες_bit_απρόσημου_ακεραίου stdc_trailing_ones_ui
#define τελ1_ακ stdc_trailing_ones_ui

/* stdc_trailing_ones_ul — Μετρά συνεχόμενες μονάδες από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define τελικές_μονάδες_bit_απρόσημου_μακρού stdc_trailing_ones_ul
#define τελ1_μ stdc_trailing_ones_ul

/* stdc_trailing_ones_ull — Μετρά συνεχόμενες μονάδες από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define τελικές_μονάδες_bit_απρόσημου_πολύ_μακρού stdc_trailing_ones_ull
#define τελ1_μμ stdc_trailing_ones_ull

/* stdc_first_leading_zero_uc — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πρώτο_αρχικό_μηδενικό_bit_απρόσημου_χαρακτήρα stdc_first_leading_zero_uc
#define πρώτο0_αρ_χ stdc_first_leading_zero_uc

/* stdc_first_leading_zero_us — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πρώτο_αρχικό_μηδενικό_bit_απρόσημου_βραχέος stdc_first_leading_zero_us
#define πρώτο0_αρ_β stdc_first_leading_zero_us

/* stdc_first_leading_zero_ui — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πρώτο_αρχικό_μηδενικό_bit_απρόσημου_ακεραίου stdc_first_leading_zero_ui
#define πρώτο0_αρ_ακ stdc_first_leading_zero_ui

/* stdc_first_leading_zero_ul — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πρώτο_αρχικό_μηδενικό_bit_απρόσημου_μακρού stdc_first_leading_zero_ul
#define πρώτο0_αρ_μ stdc_first_leading_zero_ul

/* stdc_first_leading_zero_ull — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πρώτο_αρχικό_μηδενικό_bit_απρόσημου_πολύ_μακρού stdc_first_leading_zero_ull
#define πρώτο0_αρ_μμ stdc_first_leading_zero_ull

/* stdc_first_leading_one_uc — Επιστρέφει τη θέση της πρώτης μονάδας bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πρώτη_αρχική_μονάδα_bit_απρόσημου_χαρακτήρα stdc_first_leading_one_uc
#define πρώτη1_αρ_χ stdc_first_leading_one_uc

/* stdc_first_leading_one_us — Επιστρέφει τη θέση της πρώτης μονάδας bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πρώτη_αρχική_μονάδα_bit_απρόσημου_βραχέος stdc_first_leading_one_us
#define πρώτη1_αρ_β stdc_first_leading_one_us

/* stdc_first_leading_one_ui — Επιστρέφει τη θέση της πρώτης μονάδας bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πρώτη_αρχική_μονάδα_bit_απρόσημου_ακεραίου stdc_first_leading_one_ui
#define πρώτη1_αρ_ακ stdc_first_leading_one_ui

/* stdc_first_leading_one_ul — Επιστρέφει τη θέση της πρώτης μονάδας bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πρώτη_αρχική_μονάδα_bit_απρόσημου_μακρού stdc_first_leading_one_ul
#define πρώτη1_αρ_μ stdc_first_leading_one_ul

/* stdc_first_leading_one_ull — Επιστρέφει τη θέση της πρώτης μονάδας bit από το πιο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πρώτη_αρχική_μονάδα_bit_απρόσημου_πολύ_μακρού stdc_first_leading_one_ull
#define πρώτη1_αρ_μμ stdc_first_leading_one_ull

/* stdc_first_trailing_zero_uc — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πρώτο_τελικό_μηδενικό_bit_απρόσημου_χαρακτήρα stdc_first_trailing_zero_uc
#define πρώτο0_δεξ_χ stdc_first_trailing_zero_uc

/* stdc_first_trailing_zero_us — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πρώτο_τελικό_μηδενικό_bit_απρόσημου_βραχέος stdc_first_trailing_zero_us
#define πρώτο0_δεξ_β stdc_first_trailing_zero_us

/* stdc_first_trailing_zero_ui — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πρώτο_τελικό_μηδενικό_bit_απρόσημου_ακεραίου stdc_first_trailing_zero_ui
#define πρώτο0_δεξ_ακ stdc_first_trailing_zero_ui

/* stdc_first_trailing_zero_ul — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πρώτο_τελικό_μηδενικό_bit_απρόσημου_μακρού stdc_first_trailing_zero_ul
#define πρώτο0_δεξ_μ stdc_first_trailing_zero_ul

/* stdc_first_trailing_zero_ull — Επιστρέφει τη θέση του πρώτου μηδενικού bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πρώτο_τελικό_μηδενικό_bit_απρόσημου_πολύ_μακρού stdc_first_trailing_zero_ull
#define πρώτο0_δεξ_μμ stdc_first_trailing_zero_ull

/* stdc_first_trailing_one_uc — Επιστρέφει τη θέση της πρώτης μονάδας bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πρώτη_τελική_μονάδα_bit_απρόσημου_χαρακτήρα stdc_first_trailing_one_uc
#define πρώτη1_δεξ_χ stdc_first_trailing_one_uc

/* stdc_first_trailing_one_us — Επιστρέφει τη θέση της πρώτης μονάδας bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πρώτη_τελική_μονάδα_bit_απρόσημου_βραχέος stdc_first_trailing_one_us
#define πρώτη1_δεξ_β stdc_first_trailing_one_us

/* stdc_first_trailing_one_ui — Επιστρέφει τη θέση της πρώτης μονάδας bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πρώτη_τελική_μονάδα_bit_απρόσημου_ακεραίου stdc_first_trailing_one_ui
#define πρώτη1_δεξ_ακ stdc_first_trailing_one_ui

/* stdc_first_trailing_one_ul — Επιστρέφει τη θέση της πρώτης μονάδας bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πρώτη_τελική_μονάδα_bit_απρόσημου_μακρού stdc_first_trailing_one_ul
#define πρώτη1_δεξ_μ stdc_first_trailing_one_ul

/* stdc_first_trailing_one_ull — Επιστρέφει τη θέση της πρώτης μονάδας bit από το λιγότερο σημαντικό άκρο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πρώτη_τελική_μονάδα_bit_απρόσημου_πολύ_μακρού stdc_first_trailing_one_ull
#define πρώτη1_δεξ_μμ stdc_first_trailing_one_ull

/* stdc_count_zeros_uc — Μετρά όλα τα μηδενικά bit της unsigned αναπαράστασης. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πλήθος_μηδενικών_bit_απρόσημου_χαρακτήρα stdc_count_zeros_uc
#define πλήθ0_χ stdc_count_zeros_uc

/* stdc_count_zeros_us — Μετρά όλα τα μηδενικά bit της unsigned αναπαράστασης. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πλήθος_μηδενικών_bit_απρόσημου_βραχέος stdc_count_zeros_us
#define πλήθ0_β stdc_count_zeros_us

/* stdc_count_zeros_ui — Μετρά όλα τα μηδενικά bit της unsigned αναπαράστασης. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πλήθος_μηδενικών_bit_απρόσημου_ακεραίου stdc_count_zeros_ui
#define πλήθ0_ακ stdc_count_zeros_ui

/* stdc_count_zeros_ul — Μετρά όλα τα μηδενικά bit της unsigned αναπαράστασης. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πλήθος_μηδενικών_bit_απρόσημου_μακρού stdc_count_zeros_ul
#define πλήθ0_μ stdc_count_zeros_ul

/* stdc_count_zeros_ull — Μετρά όλα τα μηδενικά bit της unsigned αναπαράστασης. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πλήθος_μηδενικών_bit_απρόσημου_πολύ_μακρού stdc_count_zeros_ull
#define πλήθ0_μμ stdc_count_zeros_ull

/* stdc_count_ones_uc — Μετρά όλα τα bit που είναι 1. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πλήθος_μονάδων_bit_απρόσημου_χαρακτήρα stdc_count_ones_uc
#define πλήθ1_χ stdc_count_ones_uc

/* stdc_count_ones_us — Μετρά όλα τα bit που είναι 1. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πλήθος_μονάδων_bit_απρόσημου_βραχέος stdc_count_ones_us
#define πλήθ1_β stdc_count_ones_us

/* stdc_count_ones_ui — Μετρά όλα τα bit που είναι 1. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πλήθος_μονάδων_bit_απρόσημου_ακεραίου stdc_count_ones_ui
#define πλήθ1_ακ stdc_count_ones_ui

/* stdc_count_ones_ul — Μετρά όλα τα bit που είναι 1. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πλήθος_μονάδων_bit_απρόσημου_μακρού stdc_count_ones_ul
#define πλήθ1_μ stdc_count_ones_ul

/* stdc_count_ones_ull — Μετρά όλα τα bit που είναι 1. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πλήθος_μονάδων_bit_απρόσημου_πολύ_μακρού stdc_count_ones_ull
#define πλήθ1_μμ stdc_count_ones_ull

/* stdc_has_single_bit_uc — Ελέγχει αν η τιμή έχει ακριβώς ένα bit ίσο με 1, δηλαδή είναι δύναμη του δύο. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define έχει_ένα_bit_απρόσημου_χαρακτήρα stdc_has_single_bit_uc
#define ένα_δυφ_χ stdc_has_single_bit_uc

/* stdc_has_single_bit_us — Ελέγχει αν η τιμή έχει ακριβώς ένα bit ίσο με 1, δηλαδή είναι δύναμη του δύο. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define έχει_ένα_bit_απρόσημου_βραχέος stdc_has_single_bit_us
#define ένα_δυφ_β stdc_has_single_bit_us

/* stdc_has_single_bit_ui — Ελέγχει αν η τιμή έχει ακριβώς ένα bit ίσο με 1, δηλαδή είναι δύναμη του δύο. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define έχει_ένα_bit_απρόσημου_ακεραίου stdc_has_single_bit_ui
#define ένα_δυφ_ακ stdc_has_single_bit_ui

/* stdc_has_single_bit_ul — Ελέγχει αν η τιμή έχει ακριβώς ένα bit ίσο με 1, δηλαδή είναι δύναμη του δύο. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define έχει_ένα_bit_απρόσημου_μακρού stdc_has_single_bit_ul
#define ένα_δυφ_μ stdc_has_single_bit_ul

/* stdc_has_single_bit_ull — Ελέγχει αν η τιμή έχει ακριβώς ένα bit ίσο με 1, δηλαδή είναι δύναμη του δύο. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define έχει_ένα_bit_απρόσημου_πολύ_μακρού stdc_has_single_bit_ull
#define ένα_δυφ_μμ stdc_has_single_bit_ull

/* stdc_bit_width_uc — Υπολογίζει το ελάχιστο πλήθος bit που χρειάζεται για να αναπαραστήσει unsigned τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define πλάτος_bit_απρόσημου_χαρακτήρα stdc_bit_width_uc
#define δυφ_πλ_χ stdc_bit_width_uc

/* stdc_bit_width_us — Υπολογίζει το ελάχιστο πλήθος bit που χρειάζεται για να αναπαραστήσει unsigned τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define πλάτος_bit_απρόσημου_βραχέος stdc_bit_width_us
#define δυφ_πλ_β stdc_bit_width_us

/* stdc_bit_width_ui — Υπολογίζει το ελάχιστο πλήθος bit που χρειάζεται για να αναπαραστήσει unsigned τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define πλάτος_bit_απρόσημου_ακεραίου stdc_bit_width_ui
#define δυφ_πλ_ακ stdc_bit_width_ui

/* stdc_bit_width_ul — Υπολογίζει το ελάχιστο πλήθος bit που χρειάζεται για να αναπαραστήσει unsigned τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define πλάτος_bit_απρόσημου_μακρού stdc_bit_width_ul
#define δυφ_πλ_μ stdc_bit_width_ul

/* stdc_bit_width_ull — Υπολογίζει το ελάχιστο πλήθος bit που χρειάζεται για να αναπαραστήσει unsigned τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define πλάτος_bit_απρόσημου_πολύ_μακρού stdc_bit_width_ull
#define δυφ_πλ_μμ stdc_bit_width_ull

/* stdc_bit_floor_uc — Επιστρέφει τη μεγαλύτερη δύναμη του δύο που δεν υπερβαίνει την τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define δύναμη_δύο_κάτω_απρόσημου_χαρακτήρα stdc_bit_floor_uc
#define δυφ_κάτω_χ stdc_bit_floor_uc

/* stdc_bit_floor_us — Επιστρέφει τη μεγαλύτερη δύναμη του δύο που δεν υπερβαίνει την τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define δύναμη_δύο_κάτω_απρόσημου_βραχέος stdc_bit_floor_us
#define δυφ_κάτω_β stdc_bit_floor_us

/* stdc_bit_floor_ui — Επιστρέφει τη μεγαλύτερη δύναμη του δύο που δεν υπερβαίνει την τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define δύναμη_δύο_κάτω_απρόσημου_ακεραίου stdc_bit_floor_ui
#define δυφ_κάτω_ακ stdc_bit_floor_ui

/* stdc_bit_floor_ul — Επιστρέφει τη μεγαλύτερη δύναμη του δύο που δεν υπερβαίνει την τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define δύναμη_δύο_κάτω_απρόσημου_μακρού stdc_bit_floor_ul
#define δυφ_κάτω_μ stdc_bit_floor_ul

/* stdc_bit_floor_ull — Επιστρέφει τη μεγαλύτερη δύναμη του δύο που δεν υπερβαίνει την τιμή. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define δύναμη_δύο_κάτω_απρόσημου_πολύ_μακρού stdc_bit_floor_ull
#define δυφ_κάτω_μμ stdc_bit_floor_ull

/* stdc_bit_ceil_uc — Βρίσκει τη μικρότερη δύναμη του δύο τουλάχιστον ίση με την είσοδο· επιστρέφει μηδέν αν δεν χωρά στον τύπο. */
#define δύναμη_δύο_πάνω_απρόσημου_χαρακτήρα stdc_bit_ceil_uc
#define δυφ_άνω_χ stdc_bit_ceil_uc

/* stdc_bit_ceil_us — Βρίσκει τη μικρότερη δύναμη του δύο τουλάχιστον ίση με την είσοδο· επιστρέφει μηδέν αν δεν χωρά στον τύπο. */
#define δύναμη_δύο_πάνω_απρόσημου_βραχέος stdc_bit_ceil_us
#define δυφ_άνω_β stdc_bit_ceil_us

/* stdc_bit_ceil_ui — Βρίσκει τη μικρότερη δύναμη του δύο τουλάχιστον ίση με την είσοδο· επιστρέφει μηδέν αν δεν χωρά στον τύπο. */
#define δύναμη_δύο_πάνω_απρόσημου_ακεραίου stdc_bit_ceil_ui
#define δυφ_άνω_ακ stdc_bit_ceil_ui

/* stdc_bit_ceil_ul — Βρίσκει τη μικρότερη δύναμη του δύο τουλάχιστον ίση με την είσοδο· επιστρέφει μηδέν αν δεν χωρά στον τύπο. */
#define δύναμη_δύο_πάνω_απρόσημου_μακρού stdc_bit_ceil_ul
#define δυφ_άνω_μ stdc_bit_ceil_ul

/* stdc_bit_ceil_ull — Βρίσκει τη μικρότερη δύναμη του δύο τουλάχιστον ίση με την είσοδο· επιστρέφει μηδέν αν δεν χωρά στον τύπο. */
#define δύναμη_δύο_πάνω_απρόσημου_πολύ_μακρού stdc_bit_ceil_ull
#define δυφ_άνω_μμ stdc_bit_ceil_ull

/* stdc_rotate_left_uc — Περιστρέφει τα bit της unsigned τιμής προς τα αριστερά. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define περιστροφή_bit_αριστερά_απρόσημου_χαρακτήρα stdc_rotate_left_uc
#define περ_αρ_χ stdc_rotate_left_uc

/* stdc_rotate_left_us — Περιστρέφει τα bit της unsigned τιμής προς τα αριστερά. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define περιστροφή_bit_αριστερά_απρόσημου_βραχέος stdc_rotate_left_us
#define περ_αρ_β stdc_rotate_left_us

/* stdc_rotate_left_ui — Περιστρέφει τα bit της unsigned τιμής προς τα αριστερά. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define περιστροφή_bit_αριστερά_απρόσημου_ακεραίου stdc_rotate_left_ui
#define περ_αρ_ακ stdc_rotate_left_ui

/* stdc_rotate_left_ul — Περιστρέφει τα bit της unsigned τιμής προς τα αριστερά. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define περιστροφή_bit_αριστερά_απρόσημου_μακρού stdc_rotate_left_ul
#define περ_αρ_μ stdc_rotate_left_ul

/* stdc_rotate_left_ull — Περιστρέφει τα bit της unsigned τιμής προς τα αριστερά. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define περιστροφή_bit_αριστερά_απρόσημου_πολύ_μακρού stdc_rotate_left_ull
#define περ_αρ_μμ stdc_rotate_left_ull

/* stdc_rotate_right_uc — Περιστρέφει τα bit της unsigned τιμής προς τα δεξιά. Αυτή είναι η ρητή παραλλαγή για απρόσημου χαρακτήρα. */
#define περιστροφή_bit_δεξιά_απρόσημου_χαρακτήρα stdc_rotate_right_uc
#define περ_δεξ_χ stdc_rotate_right_uc

/* stdc_rotate_right_us — Περιστρέφει τα bit της unsigned τιμής προς τα δεξιά. Αυτή είναι η ρητή παραλλαγή για απρόσημου βραχέος. */
#define περιστροφή_bit_δεξιά_απρόσημου_βραχέος stdc_rotate_right_us
#define περ_δεξ_β stdc_rotate_right_us

/* stdc_rotate_right_ui — Περιστρέφει τα bit της unsigned τιμής προς τα δεξιά. Αυτή είναι η ρητή παραλλαγή για απρόσημου ακεραίου. */
#define περιστροφή_bit_δεξιά_απρόσημου_ακεραίου stdc_rotate_right_ui
#define περ_δεξ_ακ stdc_rotate_right_ui

/* stdc_rotate_right_ul — Περιστρέφει τα bit της unsigned τιμής προς τα δεξιά. Αυτή είναι η ρητή παραλλαγή για απρόσημου μακρού. */
#define περιστροφή_bit_δεξιά_απρόσημου_μακρού stdc_rotate_right_ul
#define περ_δεξ_μ stdc_rotate_right_ul

/* stdc_rotate_right_ull — Περιστρέφει τα bit της unsigned τιμής προς τα δεξιά. Αυτή είναι η ρητή παραλλαγή για απρόσημου πολύ μακρού. */
#define περιστροφή_bit_δεξιά_απρόσημου_πολύ_μακρού stdc_rotate_right_ull
#define περ_δεξ_μμ stdc_rotate_right_ull

#endif /* ELLINIKA_C_ELLINIKA_STDBIT_H */
