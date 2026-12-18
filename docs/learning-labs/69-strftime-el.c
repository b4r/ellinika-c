#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <time.h>
ακέραιος κύρια(κενό) {
    δομή tm t = {0}; t.tm_year = 124; t.tm_mon = 0; t.tm_mday = 2;
    χαρακτήρας out[32];
    αν (μορφοποίησε_χρόνο(out, μέγεθος out, "%Y-%m-%d", &t) == 0) επέστρεψε 1;
    εμφάνισε_γραμμή(out);
}
