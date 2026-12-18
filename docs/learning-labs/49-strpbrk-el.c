#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    σταθερός χαρακτήρας *p = βρες_οποιονδήποτε_χαρακτήρα("rhythm", "aeiouy");
    αν (!p) επέστρεψε 1;
    εμφάνισε_γραμμή(p);
}
