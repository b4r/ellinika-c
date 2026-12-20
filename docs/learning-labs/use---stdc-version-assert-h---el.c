#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <assert.h>

ακέραιος κύρια(κενό) {
#ifdef __STDC_VERSION_ASSERT_H__
    εμφάνισε_γραμμή(έκδοση_κεφαλίδας_διαβεβαιώσεων >= 202311L
        ? "C23 or later" : "earlier");
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
