#include <stdio.h>
#include <complex.h>

int main(void) {
    #ifdef imaginary
    double _Imaginary value = _Imaginary_I;
    printf("%.0f\n", cimag(value));
    #else
    puts("unsupported");
    #endif
    return 0;
}
