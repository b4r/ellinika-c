#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)log1p(1.0));
    return 0;
}
