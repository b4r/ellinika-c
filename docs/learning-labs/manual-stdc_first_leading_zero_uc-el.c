#include <ellinika-c/ελληνικά.h>
#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    unsigned char value = (unsigned char)(UCHAR_MAX ^ (UCHAR_MAX >> 3));
    εμφάνισε("%llu\n", (unsigned long long)πρώτο_αρχικό_μηδενικό_μπιτ_απρόσημου_χαρακτήρα(value));
    επέστρεψε 0;
}
