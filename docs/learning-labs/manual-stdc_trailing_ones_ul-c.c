#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(7);
    printf("%llu\n", (unsigned long long)stdc_trailing_ones_ul(value));
    return 0;
}
