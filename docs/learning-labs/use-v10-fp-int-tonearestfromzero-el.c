#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <math.h>
#include <inttypes.h>

ακέραιος κύρια(κενό) {
#ifdef FP_INT_TONEARESTFROMZERO
    ακμεγ τιμή = ακ_απόπ(
        2.5, στρογγύλευση_ακεραίου_στο_πλησιέστερο_μακριά_από_μηδέν, 8);
    εμφάνισε("%" εμφ_10_μεγ "\n", τιμή);
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
