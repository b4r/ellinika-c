#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(UINT_MAX ^ (UINT_MAX >> 3));
    printf("%llu\n", (unsigned long long)stdc_leading_ones_ui(value));
    return 0;
}
