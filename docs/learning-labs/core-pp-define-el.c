#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#define TWICE(x) (2 * (x))
    εμφάνισε("%d\n", TWICE(20 + 1));
#undef TWICE
    επέστρεψε 0;
}
