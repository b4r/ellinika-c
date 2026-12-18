#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    σταθερός χαρακτήρας s[] = "abc\0xyz";
    εμφάνισε("%zu %zu\n", μήκος_κειμένου(s), μέγεθος s);
    επέστρεψε 0;
}
