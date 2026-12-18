#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fdimf(2.0f, 5.0f));
    return 0;
}
