#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <complex.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_COMPLEX_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_μιγαδικών >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
