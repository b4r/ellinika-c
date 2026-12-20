#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdatomic.h>

ακέραιος κύρια(κενό) {
    ακέραιος τρόπος = ατομικός_χαρακτήρας16_χωρίς_κλείδωμα;
    εμφάνισε_γραμμή(τρόπος == 2 ? "always" : τρόπος == 1 ? "sometimes" : "never");
    επέστρεψε 0;
}
