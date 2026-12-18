#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(5);
    printf("%llu\n", (unsigned long long)stdc_count_ones_ul(value));
    return 0;
}
