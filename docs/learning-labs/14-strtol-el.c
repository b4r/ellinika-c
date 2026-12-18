#include <ellinika-c/ελληνικά.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας *end;
    errno = 0;
    μακρύς n = κείμενο_σε_μακρύ("123xyz", &end, 10);
    αν (errno == ERANGE) επέστρεψε 1;
    εμφάνισε("%ld %s\n", n, end);
}
