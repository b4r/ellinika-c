#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <stdlib.h>
ακέραιος κύρια(κενό) {
    σταθερός χαρακτήρας *v = μεταβλητή_περιβάλλοντος("ELLINIKA_C_TEST_VARIABLE_UNLIKELY_TO_EXIST");
    εμφάνισε_γραμμή(v ? "set" : "unset");
}
