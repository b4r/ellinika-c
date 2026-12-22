#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <fenv.h>

ακέραιος κύρια(κενό) {
#ifdef USE_STDC_PRAGMA
#pragma STDC FENV_ROUND FE_TONEAREST
#endif
    διπλός x = 1.5;
    εμφάνισε("%.1f\n", x * 2.0 + 1.0);
    επέστρεψε 0;
}
