#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)copysign(3.0, -2.0));
    return 0;
}
