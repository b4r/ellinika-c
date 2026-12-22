#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#define SECOND 1
#if 0
    εμφάνισε_γραμμή("first");
#elifdef SECOND
    εμφάνισε_γραμμή("second");
#elifndef THIRD
    εμφάνισε_γραμμή("fallback");
#endif
    επέστρεψε 0;
}
