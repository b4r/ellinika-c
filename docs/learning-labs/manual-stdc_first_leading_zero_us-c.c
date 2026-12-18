#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned short value = (unsigned short)(USHRT_MAX ^ (USHRT_MAX >> 3));
    printf("%llu\n", (unsigned long long)stdc_first_leading_zero_us(value));
    return 0;
}
