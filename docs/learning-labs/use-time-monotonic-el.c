#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <time.h>

ακέραιος κύρια(κενό) {
#ifdef TIME_MONOTONIC
    δομή χρ_νανο τιμή;
    ακέραιος αποτέλεσμα = πάρε_χρ(&τιμή, βάση_χρόνου_μονότονη);
    εμφάνισε_γραμμή(αποτέλεσμα == βάση_χρόνου_μονότονη ? "read" : "failed");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
