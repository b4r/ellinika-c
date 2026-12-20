#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdint.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDINT_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_ακεραίων_καθορισμένου_πλάτους >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
