#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)erfl(0.0L));
    return 0;
}
