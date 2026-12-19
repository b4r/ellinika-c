#include <stdio.h>
#include <complex.h>

int main(void) {
    double _Complex value = 3.0 + 4.0 * I;
    printf("%.0f %.0f\n", creal(value), cimag(value));
    return 0;
}
