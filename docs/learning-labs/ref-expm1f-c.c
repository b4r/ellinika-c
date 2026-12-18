#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)expm1f(1.0f));
    return 0;
}
