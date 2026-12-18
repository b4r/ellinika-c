#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    ακέραιος power;
    πραγματικός part = διάσπασε_δυαδικό_εκθέτη_απλής_ακρίβειας(12.0f, &power);
    αν (part != 0.75 || power != 4) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
