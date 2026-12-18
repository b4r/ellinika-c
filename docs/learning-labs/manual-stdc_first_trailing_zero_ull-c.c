#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long long value = (unsigned long long)(7);
    printf("%llu\n", (unsigned long long)stdc_first_trailing_zero_ull(value));
    return 0;
}
