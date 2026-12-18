#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fmodl(7.0L, 4.0L));
    return 0;
}
