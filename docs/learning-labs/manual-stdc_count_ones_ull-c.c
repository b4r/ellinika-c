#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long long value = (unsigned long long)(5);
    printf("%llu\n", (unsigned long long)stdc_count_ones_ull(value));
    return 0;
}
