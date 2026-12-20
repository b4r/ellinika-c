#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <math.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_MATH_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_μαθηματικών >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
