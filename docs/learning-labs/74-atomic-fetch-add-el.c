#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdatomic.h>
ακέραιος κύρια(κενό) {
    ατομικός_ακέραιος count = 5;
    ακέραιος old = ατομική_πρόσθεση(&count, 3);
    εμφάνισε("old: %d, new: %d\n", old, φόρτωσε_ατομικά(&count));
    επέστρεψε 0;
}
