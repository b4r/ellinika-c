#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
noreturn κενό finish(κενό) { εμφάνισε_γραμμή("done"); έξοδος(0); }

ακέραιος κύρια(κενό) {
    finish();
    επέστρεψε 0;
}
