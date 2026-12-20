#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <wchar.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_WCHAR_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_ευρέων_χαρακτήρων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
