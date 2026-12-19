#include <ellinika-c/ελληνικά.h>
#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    unsigned int value = (unsigned int)(UINT_MAX ^ (UINT_MAX >> 3));
    εμφάνισε("%llu\n", (unsigned long long)αρχικές_μονάδες_μπιτ_απρόσημου_ακεραίου(value));
    επέστρεψε 0;
}
