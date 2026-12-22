#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    σταθερός χαρακτήρας s[2] = {'4', '2'};
    εμφάνισε("%zu\n", μέτρησε_κείμενο_με_όριο(s, μέγεθος s));
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
