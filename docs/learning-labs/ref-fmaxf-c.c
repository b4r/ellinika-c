#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fmaxf(2.0f, 5.0f));
    return 0;
}
