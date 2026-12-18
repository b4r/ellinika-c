#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long long value = (unsigned long long)(8);
    printf("%llu\n", (unsigned long long)stdc_has_single_bit_ull(value));
    return 0;
}
