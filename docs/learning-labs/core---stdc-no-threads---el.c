#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#if defined(__STDC_NO_ATOMICS__) || defined(__STDC_NO_THREADS__)
    εμφάνισε_γραμμή("limited");
#else
    εμφάνισε_γραμμή("check headers");
#endif
    επέστρεψε 0;
}
