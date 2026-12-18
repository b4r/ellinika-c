#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    ακέραιος q;
    μακρύς διπλός r = υπόλοιπο_και_πηλίκο_εκτεταμένης_ακρίβειας(7.0L, 4.0L, &q);
    αν (r != -1 || q != 2) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
