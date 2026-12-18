#include <ellinika-c/ελληνικά.h>
#include <complex.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    float complex result = προβολή_μιγαδικού_απλής_ακρίβειας((float complex)(3.0+4.0*I));
    εμφάνισε("%.1f %.1f\n", (double)crealf(result) + 0.0, (double)cimagf(result) + 0.0);
    επέστρεψε 0;
}
