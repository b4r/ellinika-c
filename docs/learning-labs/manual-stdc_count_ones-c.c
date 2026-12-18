#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(5);
    printf("%llu\n", (unsigned long long)stdc_count_ones(value));
    return 0;
}
