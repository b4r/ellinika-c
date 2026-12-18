#include <stdio.h>
#include <complex.h>
int main(void) {
    if (!(CMPLXF(2.0, 3.0) == 2.0 + 3.0 * I)) return 1;
    puts("ok");
    return 0;
}
