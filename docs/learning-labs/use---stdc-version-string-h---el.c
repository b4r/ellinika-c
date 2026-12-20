#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STRING_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_συμβολοσειρών >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
