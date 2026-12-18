#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fma(2.0, 3.0, 1.0));
    return 0;
}
