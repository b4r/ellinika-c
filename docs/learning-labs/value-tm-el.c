#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <time.h>

ακέραιος κύρια(κενό) {
    δομή ημερολογιακή_δομή date = {.tm_year = 126, .tm_mon = 0, .tm_mday = 5};
    εμφάνισε("%04d-%02d-%02d\n", date.tm_year + 1900, date.tm_mon + 1, date.tm_mday);
    επέστρεψε 0;
}
