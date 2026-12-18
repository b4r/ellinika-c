#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    σταθερός χαρακτήρας text[] = "\xCE\xB1";
    εμφάνισε("%zu\n", μήκος_κειμένου(text));
    επέστρεψε 0;
}
