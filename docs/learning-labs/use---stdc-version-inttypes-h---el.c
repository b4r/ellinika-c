#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <inttypes.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_INTTYPES_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_μορφοποίησης_ακεραίων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
