#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)copysignf(3.0f, -2.0f));
    return 0;
}
