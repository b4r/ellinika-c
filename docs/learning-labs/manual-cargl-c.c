#include <complex.h>
#include <stdio.h>
int main(void) {
    long double result = cargl((long double complex)(1.0));
    printf("%.1f\n", (double)result + 0.0);
    return 0;
}
