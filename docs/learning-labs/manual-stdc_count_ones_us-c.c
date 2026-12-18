#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned short value = (unsigned short)(5);
    printf("%llu\n", (unsigned long long)stdc_count_ones_us(value));
    return 0;
}
