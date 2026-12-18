#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <uchar.h>
#include <limits.h>
#include <wchar.h>
ακέραιος κύρια(κενό) {
    κατάσταση_πολυbyte st = {0};
    χαρακτήρας b[μέγιστο_bytes_πολυbyte_χαρακτήρα];
    αν (!(utf16_σε_πολυbyte(b, 'A', &st) == 1 && b[0] == 'A')) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
