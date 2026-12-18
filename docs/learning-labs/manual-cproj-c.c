#include <complex.h>
#include <stdio.h>
int main(void) {
    double complex result = cproj(3.0+4.0*I);
    printf("%.1f %.1f\n", (double)creal(result) + 0.0, (double)cimag(result) + 0.0);
    return 0;
}
