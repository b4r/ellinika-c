#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fminimum_mag(-7.0, 5.0));
    return 0;
}
