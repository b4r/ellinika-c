#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)log1pf(1.0f));
    return 0;
}
