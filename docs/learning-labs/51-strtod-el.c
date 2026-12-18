#include <ellinika-c/ελληνικά.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
ακέραιος κύρια(κενό) {
    χαρακτήρας *end; errno = 0;
    διπλός x = κείμενο_σε_διπλό("2.5x", &end);
    αν (errno || *end != 'x') επέστρεψε 1;
    εμφάνισε("%.1f\n", x);
}
