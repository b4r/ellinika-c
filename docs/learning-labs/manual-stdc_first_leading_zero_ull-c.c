#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long long value = (unsigned long long)(ULLONG_MAX ^ (ULLONG_MAX >> 3));
    printf("%llu\n", (unsigned long long)stdc_first_leading_zero_ull(value));
    return 0;
}
