#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDIO_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_εισόδου_εξόδου >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
