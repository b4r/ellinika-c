#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long long value = (unsigned long long)(ULLONG_MAX - 1);
    printf("%llu\n", (unsigned long long)stdc_count_zeros_ull(value));
    return 0;
}
