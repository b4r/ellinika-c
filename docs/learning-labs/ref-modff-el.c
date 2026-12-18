#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>
#include <ellinika-c/ellinika_math.h>
#include <stdio.h>
#include <math.h>
ακέραιος κύρια(κενό) {
    πραγματικός whole;
    πραγματικός part = διάσπασε_κλασματικό_μέρος_απλής_ακρίβειας(-3.5f, &whole);
    αν (part != -0.5 || whole != -3) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
