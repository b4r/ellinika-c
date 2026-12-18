#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(8);
    printf("%llu\n", (unsigned long long)stdc_has_single_bit_ul(value));
    return 0;
}
