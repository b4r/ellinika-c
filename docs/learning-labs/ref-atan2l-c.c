#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)atan2l(1.0L, -1.0L));
    return 0;
}
