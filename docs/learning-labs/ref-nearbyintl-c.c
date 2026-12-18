#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)nearbyintl(2.3L));
    return 0;
}
