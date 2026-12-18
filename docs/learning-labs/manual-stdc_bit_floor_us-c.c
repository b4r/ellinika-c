#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned short value = (unsigned short)(13);
    printf("%llu\n", (unsigned long long)stdc_bit_floor_us(value));
    return 0;
}
