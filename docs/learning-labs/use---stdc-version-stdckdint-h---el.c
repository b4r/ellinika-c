#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdckdint.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDCKDINT_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_ελεγχόμενης_αριθμητικής >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
