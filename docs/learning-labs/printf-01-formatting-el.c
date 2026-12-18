#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stddef.h>
ακέραιος κύρια(κενό) {
    απρόσημος ακέραιος value = 42u;
    τύπος_μεγέθους count = 5;
    εμφάνισε("decimal: %u\nhex: %#x\noctal: %#o\n", value, value, value);
    εμφάνισε("objects: %zu, progress: 75%%\n", count);
    επέστρεψε 0;
}
