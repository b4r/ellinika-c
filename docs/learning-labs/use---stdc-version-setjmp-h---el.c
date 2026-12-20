#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <setjmp.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_SETJMP_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_μη_τοπικών_αλμάτων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
