#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fmal(2.0L, 3.0L, 1.0L));
    return 0;
}
