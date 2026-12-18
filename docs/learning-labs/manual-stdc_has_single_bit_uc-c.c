#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char value = (unsigned char)(8);
    printf("%llu\n", (unsigned long long)stdc_has_single_bit_uc(value));
    return 0;
}
