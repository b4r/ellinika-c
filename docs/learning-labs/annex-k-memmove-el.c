#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    χαρακτήρας dst[] = "042";
    αν (μετακίνησε_μνήμη_με_έλεγχο(dst, μέγεθος dst, dst + 1, 3)) επέστρεψε 1;
    εμφάνισε_γραμμή(dst);
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
