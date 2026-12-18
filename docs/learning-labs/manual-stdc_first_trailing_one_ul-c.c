#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned long value = (unsigned long)(8);
    printf("%llu\n", (unsigned long long)stdc_first_trailing_one_ul(value));
    return 0;
}
