#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)llogbl(8.0L));
    return 0;
}
