#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdalign.h>

ακέραιος κύρια(κενό) {
#if defined(__alignas_is_defined) && defined(__alignof_is_defined)
    alignas(διπλός) απρόσημος χαρακτήρας storage[μέγεθος(διπλός)];
    εμφάνισε_γραμμή(alignof(διπλός) > 0 και μέγεθος storage == μέγεθος(διπλός) ? "ready" : "bad");
#else
    εμφάνισε_γραμμή("no macros");
#endif
    επέστρεψε 0;
}
