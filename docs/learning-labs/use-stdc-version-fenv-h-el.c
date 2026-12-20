#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <fenv.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_FENV_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_περιβάλλοντος_κινητής_υποδιαστολής >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
