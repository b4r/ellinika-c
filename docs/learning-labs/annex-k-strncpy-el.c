#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    χαρακτήρας dst[4] = "";
    αν (αντίγραψε_μέχρι_με_έλεγχο(dst, μέγεθος dst, "42x", 2)) επέστρεψε 1;
    εμφάνισε_γραμμή(dst);
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
