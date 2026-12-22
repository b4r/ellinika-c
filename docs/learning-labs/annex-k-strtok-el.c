#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    χαρακτήρας buf[] = "4,2";
    rsize_t left = μέγεθος buf;
    χαρακτήρας *state = NULL;
    χαρακτήρας *a = χώρισε_κείμενο_με_έλεγχο(buf, &left, ",", &state);
    χαρακτήρας *b = χώρισε_κείμενο_με_έλεγχο(NULL, &left, ",", &state);
    αν (!a || !b) επέστρεψε 1;
    εμφάνισε("%s%s\n", a, b);
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
