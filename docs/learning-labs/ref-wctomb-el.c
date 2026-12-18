#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <wchar.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας b[μέγιστο_bytes_πολυbyte_χαρακτήρα];
    αν (!(ευρύ_σε_πολυbyte(b, 'A') == 1 && b[0] == 'A')) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
