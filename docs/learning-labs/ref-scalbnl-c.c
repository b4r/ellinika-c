#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)scalbnl(1.5L, 2));
    return 0;
}
