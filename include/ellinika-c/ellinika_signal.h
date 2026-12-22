#ifndef ELLINIKA_C_ELLINIKA_SIGNAL_H
#define ELLINIKA_C_ELLINIKA_SIGNAL_H

/* Generated Ελληνικά-C aliases for <signal.h>. */
#include <signal.h>

/* raise — Στέλνει το καθορισμένο σήμα στο πρόγραμμα που εκτελείται. */
#define σήκωσε_σήμα raise
#define στείλε_σ raise

/* sig_atomic_t — Ακέραιος τύπος που μπορεί να προσπελαστεί ατομικά από signal handler. */
#define ατομικός_τύπος_σήματος sig_atomic_t
#define ση_ατ sig_atomic_t

/* SIG_DFL — Ειδική τιμή για default signal handling. */
#define προεπιλεγμένος_χειριστής_σήματος SIG_DFL
#define σήμ_προ SIG_DFL

/* SIG_ERR — Τιμή σφάλματος που μπορεί να επιστρέψει `signal`. */
#define σφάλμα_χειριστή_σήματος SIG_ERR
#define σήμ_σφ SIG_ERR

/* SIG_IGN — Ειδική τιμή για αγνόηση signal όπου επιτρέπεται. */
#define αγνόησε_σήμα SIG_IGN
#define σήμ_αγν SIG_IGN

/* SIGABRT — Signal που σχετίζεται με abnormal termination/`abort`. */
#define σήμα_ακύρωσης SIGABRT
#define σήμ_ακυρ SIGABRT

/* SIGFPE — Signal για ορισμένες erroneous arithmetic operations. */
#define σήμα_αριθμητικής_εξαίρεσης SIGFPE
#define σήμ_αριθ SIGFPE

/* SIGILL — Signal για invalid machine instruction. */
#define σήμα_μη_έγκυρης_εντολής SIGILL
#define σήμ_εντ SIGILL

/* SIGINT — Σήμα διακοπής, συνήθως από διαδραστικό αίτημα. */
#define σήμα_διακοπής SIGINT
#define σήμ_διακ SIGINT

/* signal — Εγκαθιστά συνάρτηση χειρισμού σήματος ή επιλέγει την προεπιλεγμένη συμπεριφορά ή την παράβλεψη. */
#define όρισε_χειριστή_σήματος signal
#define όρ_σήμ signal

/* SIGSEGV — Signal για invalid memory access condition. */
#define σήμα_μη_έγκυρης_μνήμης SIGSEGV
#define σήμ_μνήμ SIGSEGV

/* SIGTERM — Σήμα αιτήματος τερματισμού. */
#define σήμα_τερματισμού SIGTERM
#define σήμ_τερμ SIGTERM

#endif /* ELLINIKA_C_ELLINIKA_SIGNAL_H */
