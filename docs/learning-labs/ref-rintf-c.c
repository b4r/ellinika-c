#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)rintf(2.3f));
    return 0;
}
