#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(UINT_MAX - 1);
    printf("%llu\n", (unsigned long long)stdc_count_zeros_ui(value));
    return 0;
}
