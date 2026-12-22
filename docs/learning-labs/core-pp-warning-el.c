#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#define WIDTH 8
#if WIDTH < 1
#error WIDTH must be positive
#elif WIDTH < 8
#warning small WIDTH
#endif
    εμφάνισε("%d\n", WIDTH);
    επέστρεψε 0;
}
