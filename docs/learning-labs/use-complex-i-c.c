#include <stdio.h>
#include <complex.h>

int main(void) {
    double complex value = 2.0 + 3.0 * _Complex_I;
    printf("%.0f %.0f\n", creal(value), cimag(value));
    return 0;
}
