#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(13);
    printf("%llu\n", (unsigned long long)stdc_bit_width_ul(value));
    return 0;
}
