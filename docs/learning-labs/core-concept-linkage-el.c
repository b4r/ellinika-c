#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
στατικός ακέραιος count = 42;
στατικός ακέραιος read_count(κενό) { επέστρεψε count; }

ακέραιος κύρια(κενό) {
    εμφάνισε("%d\n", read_count());
    επέστρεψε 0;
}
