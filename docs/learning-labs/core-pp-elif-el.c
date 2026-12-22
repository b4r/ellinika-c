#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#define LEVEL 2
#if LEVEL == 1
    εμφάνισε_γραμμή("one");
#elif LEVEL == 2
    εμφάνισε_γραμμή("two");
#else
    εμφάνισε_γραμμή("other");
#endif
    επέστρεψε 0;
}
