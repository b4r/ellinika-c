#define __STDC_WANT_IEC_60559_EXT__ 1
#include <stdio.h>
#include <math.h>
int main(void) {
    float a = 1;
    if (getpayloadf(&a) != -1) return 1;
    puts("ok");
    return 0;
}
