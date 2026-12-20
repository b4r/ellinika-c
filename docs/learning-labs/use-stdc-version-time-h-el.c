#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <time.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_TIME_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_χρόνου >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
