#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    σταθερός χαρακτήρας *user_text = "100% Greek";
    ακέραιος written = εμφάνισε("Message: %s\n", user_text);
    αν (written < 0) επέστρεψε 1;
    εμφάνισε("Characters written: %d\n", written);
    επέστρεψε 0;
}
