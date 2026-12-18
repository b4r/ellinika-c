#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)tgamma(5.0));
    return 0;
}
