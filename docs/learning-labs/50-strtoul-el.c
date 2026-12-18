#include <ellinika-c/ελληνικά.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας *end; errno = 0;
    απρόσημος μακρύς n = κείμενο_σε_απρόσημο_μακρύ("FF!", &end, 16);
    αν (errno || end[0] != '!') επέστρεψε 1;
    εμφάνισε("%lu\n", n);
}
