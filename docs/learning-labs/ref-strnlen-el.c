#define _POSIX_C_SOURCE 200809L
#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας s[2] = {'a', 'b'};
    αν (!(μήκος_κειμένου_μέχρι(s, 2) == 2)) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
