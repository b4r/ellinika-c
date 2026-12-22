#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    σταθερός χαρακτήρας src[] = "42";
    χαρακτήρας dst[8];
    αν (αντίγραψε_μνήμη_με_έλεγχο(dst, μέγεθος dst, src, μέγεθος src)) επέστρεψε 1;
    εμφάνισε_γραμμή(dst);
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
