#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <fenv.h>

ακέραιος κύρια(κενό) {
#ifdef FE_DIVBYZERO
    ακέραιος τρόπος = εξαίρεση_διαίρεσης_με_μηδέν;
    αν (κδ_καθεξ(τρόπος) != 0) επέστρεψε 1;
    εμφάνισε_γραμμή(κδ_έλεξ(τρόπος) ? "raised" : "clear");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
