#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdatomic.h>

ακέραιος κύρια(κενό) {
#ifdef ATOMIC_CHAR8_T_LOCK_FREE
    ακέραιος τρόπος = ατομικός_χαρακτήρας8_χωρίς_κλείδωμα;
    εμφάνισε_γραμμή(τρόπος == 2 ? "always" : τρόπος == 1 ? "sometimes" : "never");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
