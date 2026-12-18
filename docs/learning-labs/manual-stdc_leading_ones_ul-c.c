#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(ULONG_MAX ^ (ULONG_MAX >> 3));
    printf("%llu\n", (unsigned long long)stdc_leading_ones_ul(value));
    return 0;
}
