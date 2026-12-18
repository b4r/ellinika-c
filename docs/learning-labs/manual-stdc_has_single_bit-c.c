#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(8);
    printf("%llu\n", (unsigned long long)stdc_has_single_bit(value));
    return 0;
}
