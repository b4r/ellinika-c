#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stddef.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDDEF_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_βασικών_ορισμών >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
