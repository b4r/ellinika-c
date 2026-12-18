#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    ακέραιος power;
    διπλός part = διάσπασε_δυαδικό_εκθέτη(12.0, &power);
    αν (part != 0.75 || power != 4) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
