#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)hypotl(3.0L, 4.0L));
    return 0;
}
