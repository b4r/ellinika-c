#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <inttypes.h>

ακέραιος κύρια(κενό) {
#ifdef PRIBFAST32
    γαακ32 τιμή = 42;
    εμφάνισε("%#" μορφή_εκτύπωσης_δυαδικού_κεφαλαία_γρήγορου_32 "\n", τιμή);
#else
    εμφάνισε_γραμμή("unavailable");
#endif
    επέστρεψε 0;
}
