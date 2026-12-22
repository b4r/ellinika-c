#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    χαρακτήρας dst[3] = {0};
    αν (γέμισε_μνήμη_με_έλεγχο(dst, μέγεθος dst, '4', 2)) επέστρεψε 1;
    εμφάνισε_γραμμή(dst);
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
