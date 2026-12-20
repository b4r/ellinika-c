#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <fenv.h>

ακέραιος κύρια(κενό) {
#ifdef FE_DFL_MODE
    εμφάνισε_γραμμή(κδ_θτρ(προεπιλεγμένη_κατάσταση_λειτουργίας_κινητής) == 0
        ? "restored" : "failed");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
