#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned short value = (unsigned short)(USHRT_MAX - 1);
    printf("%llu\n", (unsigned long long)stdc_count_zeros_us(value));
    return 0;
}
