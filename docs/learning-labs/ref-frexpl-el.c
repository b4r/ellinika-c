#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    ακέραιος power;
    μακρύς διπλός part = διάσπασε_δυαδικό_εκθέτη_εκτεταμένης_ακρίβειας(12.0L, &power);
    αν (part != 0.75 || power != 4) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
