#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fmaf(2.0f, 3.0f, 1.0f));
    return 0;
}
