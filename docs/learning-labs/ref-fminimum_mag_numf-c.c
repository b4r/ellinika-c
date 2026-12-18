#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fminimum_mag_numf(-7.0f, 5.0f));
    return 0;
}
