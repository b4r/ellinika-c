#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <uchar.h>
#include <wchar.h>
ακέραιος κύρια(κενό) {
    κατάσταση_πολυbyte st = {0};
    χαρακτήρας32 u;
    αν (!(πολυbyte_σε_utf32(&u, "A", 1, &st) == 1 && u == 'A')) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
