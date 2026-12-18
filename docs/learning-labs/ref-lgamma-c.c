#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)lgamma(3.0));
    return 0;
}
