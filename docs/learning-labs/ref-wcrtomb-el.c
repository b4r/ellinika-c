#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <wchar.h>
#include <limits.h>
ακέραιος κύρια(κενό) {
    κατάσταση_πολυbyte st = {0};
    χαρακτήρας b[μέγιστο_bytes_πολυbyte_χαρακτήρα];
    αν (!(ευρύ_σε_πολυbyte_με_κατάσταση(b, 'A', &st) == 1 && b[0] == 'A')) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
