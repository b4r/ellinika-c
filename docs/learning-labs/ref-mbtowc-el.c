#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
ακέραιος κύρια(κενό) {
    ευρύς_χαρακτήρας u;
    αν (!(πολυμπάιτο_σε_ευρύ(&u, "A", 1) == 1 && u == 'A')) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
