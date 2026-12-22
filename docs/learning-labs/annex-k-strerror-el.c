#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό) {
#if defined(__STDC_LIB_EXT1__)
    size_t n = strerrorlen_s(EDOM);
    χαρακτήρας *text = δέσμευσε(n + 1);
    αν (!text) επέστρεψε 1;
    ακέραιος ok = !μήνυμα_σφάλματος_με_όριο(text, n + 1, EDOM) && μήκος_κειμένου(text) == n;
    αποδέσμευσε(text);
    εμφάνισε("%d\n", ok);
#else
    εμφάνισε_γραμμή("Annex K unavailable");
#endif
}
