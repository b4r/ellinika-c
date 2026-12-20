#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#ifdef _PRINTF_NAN_LEN_MAX
    εμφάνισε_γραμμή(μέγιστο_μήκος_εκτύπωσης_μη_αριθμού > 0 ? "yes" : "no");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
