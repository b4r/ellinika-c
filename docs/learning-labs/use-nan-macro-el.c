#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <math.h>

ακέραιος κύρια(κενό) {
#ifdef NAN
    εμφάνισε_γραμμή(είν_μηαρ(μη_αριθμός) ? "yes" : "no");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
