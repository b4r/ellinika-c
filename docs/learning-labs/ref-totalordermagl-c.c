#define __STDC_WANT_IEC_60559_EXT__ 1
#include <stdio.h>
#include <math.h>
int main(void) {
    long double a = -3, b = 2;
    if (totalordermagl(&a, &b)) return 1;
    puts("ok");
    return 0;
}
