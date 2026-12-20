#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <float.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_FLOAT_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_κινητής_υποδιαστολής >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
