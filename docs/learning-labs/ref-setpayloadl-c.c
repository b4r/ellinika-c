#define __STDC_WANT_IEC_60559_EXT__ 1
#include <stdio.h>
#include <math.h>
int main(void) {
    long double a;
    if (setpayloadl(&a, 1) != 0) return 1;
    puts("ok");
    return 0;
}
