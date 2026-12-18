#include <stdio.h>
#include <math.h>
int main(void) {
    printf("%.3Lf\n", (long double)hypotf(3.0f, 4.0f));
    return 0;
}
