#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)ilogb(8.0));
    return 0;
}
