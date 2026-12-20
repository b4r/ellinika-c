#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdbit.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_STDBIT_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_δυαδικών_ψηφίων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
