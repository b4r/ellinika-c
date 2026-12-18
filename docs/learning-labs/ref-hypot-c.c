#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)hypot(3.0, 4.0));
    return 0;
}
