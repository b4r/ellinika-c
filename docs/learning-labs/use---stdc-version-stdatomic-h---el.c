#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdatomic.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDATOMIC_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_ατομικών_πράξεων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
