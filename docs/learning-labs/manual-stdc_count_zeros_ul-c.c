#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(ULONG_MAX - 1);
    printf("%llu\n", (unsigned long long)stdc_count_zeros_ul(value));
    return 0;
}
