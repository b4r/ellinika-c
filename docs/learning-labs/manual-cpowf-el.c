#include <ellinika-c/ελληνικά.h>
#include <complex.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    float complex result = δύναμη_μιγαδικού_απλής_ακρίβειας((float complex)(2.0),(float complex)(3.0));
    εμφάνισε("%.1f %.1f\n", (double)crealf(result) + 0.0, (double)cimagf(result) + 0.0);
    επέστρεψε 0;
}
