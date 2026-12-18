#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdckdint.h>
#include <limits.h>
ακέραιος κύρια(κενό) {
    ακέραιος sum;
    αν (!ελεγχόμενη_πρόσθεση(&sum, μέγιστος_ακέραιος, 1)) επέστρεψε 1;
    εμφάνισε_γραμμή("overflow");
    επέστρεψε 0;
}
