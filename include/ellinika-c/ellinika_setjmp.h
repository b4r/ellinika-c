#ifndef ELLINIKA_C_ELLINIKA_SETJMP_H
#define ELLINIKA_C_ELLINIKA_SETJMP_H

/* Generated Ελληνικά-C aliases for <setjmp.h>. */
#include <setjmp.h>

/* jmp_buf — Τύπος που αποθηκεύει execution context για μη τοπικό άλμα. */
#define κατάσταση_άλματος jmp_buf
#define κατ_αλμ jmp_buf

/* longjmp — Επαναφέρει context που αποθηκεύτηκε από `setjmp`, παρακάμπτοντας κανονικό call/return. */
#define μη_τοπικό_άλμα longjmp
#define άλμα_π longjmp

/* setjmp — Αποθηκεύει execution context ώστε `longjmp` να επιστρέψει αργότερα σε αυτό. */
#define σημείο_επιστροφής setjmp
#define φύλ_π setjmp

/* __STDC_VERSION_SETJMP_H__ — Δηλώνει την έκδοση της κεφαλίδας `<setjmp.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_μη_τοπικών_αλμάτων __STDC_VERSION_SETJMP_H__
#define έκδ_άλμ __STDC_VERSION_SETJMP_H__
#define έκδοση_προτύπου_setjmp __STDC_VERSION_SETJMP_H__

#endif /* ELLINIKA_C_ELLINIKA_SETJMP_H */
