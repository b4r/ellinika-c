#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <locale.h>
ακέραιος κύρια(κενό) {
    αν (!(στοιχεία_τοπικών_ρυθμίσεων()->decimal_point[0] == '.')) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
