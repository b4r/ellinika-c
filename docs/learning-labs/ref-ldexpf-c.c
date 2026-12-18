#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)ldexpf(1.5f, 2));
    return 0;
}
