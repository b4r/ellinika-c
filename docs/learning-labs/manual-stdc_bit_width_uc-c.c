#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char value = (unsigned char)(13);
    printf("%llu\n", (unsigned long long)stdc_bit_width_uc(value));
    return 0;
}
