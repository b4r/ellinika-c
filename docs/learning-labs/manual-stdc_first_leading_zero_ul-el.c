#include <ellinika-c/ελληνικά.h>
#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    unsigned long value = (unsigned long)(ULONG_MAX ^ (ULONG_MAX >> 3));
    εμφάνισε("%llu\n", (unsigned long long)πρώτο_αρχικό_μηδενικό_μπιτ_απρόσημου_μακρού(value));
    επέστρεψε 0;
}
