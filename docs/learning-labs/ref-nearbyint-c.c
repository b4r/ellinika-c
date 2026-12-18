#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)nearbyint(2.3));
    return 0;
}
