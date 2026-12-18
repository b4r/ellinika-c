#include <complex.h>
#include <stdio.h>
int main(void) {
    float complex result = cprojf((float complex)(3.0+4.0*I));
    printf("%.1f %.1f\n", (double)crealf(result) + 0.0, (double)cimagf(result) + 0.0);
    return 0;
}
