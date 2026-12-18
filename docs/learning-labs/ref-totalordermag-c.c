#define __STDC_WANT_IEC_60559_EXT__ 1
#include <stdio.h>
#include <math.h>
int main(void) {
    double a = -3, b = 2;
    if (totalordermag(&a, &b)) return 1;
    puts("ok");
    return 0;
}
