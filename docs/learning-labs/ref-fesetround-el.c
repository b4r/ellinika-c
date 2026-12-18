#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <fenv.h>
ακέραιος κύρια(κενό) {
    ακέραιος direction = πάρε_στρογγυλοποίηση();
    αν (!(direction >= 0 && όρισε_στρογγυλοποίηση(direction) == 0)) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
