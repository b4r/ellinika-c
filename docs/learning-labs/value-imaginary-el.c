#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <complex.h>

ακέραιος κύρια(κενό) {
    #ifdef imaginary
    διπλός φανταστικός τιμή = _Imaginary_I;
    εμφάνισε("%.0f\n", φανταστικό_μέρος(τιμή));
    #else
    εμφάνισε_γραμμή("unsupported");
    #endif
    επέστρεψε 0;
}
