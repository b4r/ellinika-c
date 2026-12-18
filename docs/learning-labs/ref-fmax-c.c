#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)fmax(2.0, 5.0));
    return 0;
}
