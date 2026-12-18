#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)copysignl(3.0L, -2.0L));
    return 0;
}
