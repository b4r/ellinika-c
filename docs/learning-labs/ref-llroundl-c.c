#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)llroundl(-2.5L));
    return 0;
}
