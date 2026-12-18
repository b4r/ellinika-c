#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long long value = (unsigned long long)(13);
    printf("%llu\n", (unsigned long long)stdc_bit_floor_ull(value));
    return 0;
}
