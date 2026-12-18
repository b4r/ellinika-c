#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned short value = (unsigned short)(8);
    printf("%llu\n", (unsigned long long)stdc_first_trailing_one_us(value));
    return 0;
}
