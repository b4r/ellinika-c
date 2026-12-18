#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(8);
    printf("%llu\n", (unsigned long long)stdc_trailing_zeros_ul(value));
    return 0;
}
