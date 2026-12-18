#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)llogb(8.0));
    return 0;
}
