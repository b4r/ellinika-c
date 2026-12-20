#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <inttypes.h>

ακέραιος κύρια(κενό) {
#ifdef PRIB32
    αακ32 τιμή = 42;
    εμφάνισε("%#" μορφή_εκτύπωσης_δυαδικού_κεφαλαία_32 "\n", τιμή);
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
