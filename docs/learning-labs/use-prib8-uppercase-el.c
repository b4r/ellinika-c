#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <inttypes.h>

ακέραιος κύρια(κενό) {
#ifdef PRIB8
    αακ8 τιμή = 42;
    εμφάνισε("%#" μορφή_εκτύπωσης_δυαδικού_κεφαλαία_8 "\n", τιμή);
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
