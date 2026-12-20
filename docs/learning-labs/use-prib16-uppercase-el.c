#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <inttypes.h>

ακέραιος κύρια(κενό) {
#ifdef PRIB16
    αακ16 τιμή = 42;
    εμφάνισε("%#" μορφή_εκτύπωσης_δυαδικού_κεφαλαία_16 "\n", τιμή);
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
