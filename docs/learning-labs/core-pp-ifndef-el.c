#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#ifndef LIMIT
#define LIMIT 42
#endif
#ifdef LIMIT
#if defined(LIMIT) && LIMIT > 0
    εμφάνισε("%d\n", LIMIT);
#endif
#endif
    επέστρεψε 0;
}
