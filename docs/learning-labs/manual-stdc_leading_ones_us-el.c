#include <ellinika-c/ελληνικά.h>
#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    unsigned short value = (unsigned short)(USHRT_MAX ^ (USHRT_MAX >> 3));
    εμφάνισε("%llu\n", (unsigned long long)αρχικές_μονάδες_μπιτ_απρόσημου_βραχέος(value));
    επέστρεψε 0;
}
