#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    ακέραιος v = 0;
    ακέραιος n = διάβασε("%d", &v);
    αν (n != 1 || v != 42) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
