#include <ellinika-c/ελληνικά.h>
#include <complex.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    long double complex result = δύναμη_μιγαδικού_εκτεταμένης_ακρίβειας((long double complex)(2.0),(long double complex)(3.0));
    εμφάνισε("%.1f %.1f\n", (double)creall(result) + 0.0, (double)cimagl(result) + 0.0);
    επέστρεψε 0;
}
