#include <complex.h>
#include <stdio.h>
int main(void) {
    float result = cimagf((float complex)(3.0+4.0*I));
    printf("%.1f\n", (double)result + 0.0);
    return 0;
}
