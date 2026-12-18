#include <complex.h>
#include <stdio.h>
int main(void) {
    long double complex result = cprojl((long double complex)(3.0+4.0*I));
    printf("%.1f %.1f\n", (double)creall(result) + 0.0, (double)cimagl(result) + 0.0);
    return 0;
}
