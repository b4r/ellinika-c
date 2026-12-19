#include <ellinika-c/ελληνικά.h>
#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    unsigned char value = (unsigned char)(UCHAR_MAX - 1);
    εμφάνισε("%llu\n", (unsigned long long)πλήθος_μηδενικών_μπιτ_απρόσημου_χαρακτήρα(value));
    επέστρεψε 0;
}
