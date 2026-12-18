#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)expm1l(1.0L));
    return 0;
}
