#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <limits.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_LIMITS_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_ορίων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
