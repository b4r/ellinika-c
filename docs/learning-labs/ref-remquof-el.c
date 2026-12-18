#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    ακέραιος q;
    πραγματικός r = υπόλοιπο_και_πηλίκο_απλής_ακρίβειας(7.0f, 4.0f, &q);
    αν (r != -1 || q != 2) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
