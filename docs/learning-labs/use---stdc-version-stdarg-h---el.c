#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdarg.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDARG_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_μεταβλητών_ορισμάτων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
