#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)llrintl(2.3L));
    return 0;
}
