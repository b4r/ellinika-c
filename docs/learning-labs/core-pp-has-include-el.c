#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#ifdef __has_include
#if __has_include(<stddef.h>)
#include <stddef.h>
#define DEMO_OK 1
#endif
#endif
#ifdef DEMO_OK
    εμφάνισε_γραμμή("found");
#else
    εμφάνισε_γραμμή("no probe");
#endif
    επέστρεψε 0;
}
