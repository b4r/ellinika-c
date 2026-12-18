#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char value = (unsigned char)(5);
    printf("%llu\n", (unsigned long long)stdc_count_ones_uc(value));
    return 0;
}
