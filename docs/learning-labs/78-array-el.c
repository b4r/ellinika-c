#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    ακέραιος values[] = {4, 5, 6};
    τύπος_μεγέθους count = μέγεθος values / μέγεθος values[0];
    εμφάνισε("count: %zu, middle: %d\n", count, values[1]);
    επέστρεψε 0;
}
