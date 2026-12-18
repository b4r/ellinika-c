#define __STDC_WANT_IEC_60559_EXT__ 1
#include <stdio.h>
#include <math.h>
int main(void) {
    float a = -3, b = 2;
    if (totalordermagf(&a, &b)) return 1;
    puts("ok");
    return 0;
}
