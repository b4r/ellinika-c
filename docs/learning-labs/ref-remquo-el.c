#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    ακέραιος q;
    διπλός r = υπόλοιπο_και_πηλίκο(7.0, 4.0, &q);
    αν (r != -1 || q != 2) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
