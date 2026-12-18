#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdatomic.h>
ακέραιος κύρια(κενό) {
    ατομικός_ακέραιος a = 5;
    εμφάνισε_γραμμή(είναι_ατομικό_χωρίς_κλείδωμα(&a) ? "lock-free" : "locked");
    επέστρεψε 0;
}
