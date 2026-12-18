#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char value = (unsigned char)(UCHAR_MAX - 1);
    printf("%llu\n", (unsigned long long)stdc_count_zeros_uc(value));
    return 0;
}
