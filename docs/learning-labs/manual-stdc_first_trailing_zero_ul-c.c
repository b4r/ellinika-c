#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(7);
    printf("%llu\n", (unsigned long long)stdc_first_trailing_zero_ul(value));
    return 0;
}
