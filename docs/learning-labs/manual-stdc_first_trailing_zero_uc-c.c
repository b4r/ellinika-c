#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char value = (unsigned char)(7);
    printf("%llu\n", (unsigned long long)stdc_first_trailing_zero_uc(value));
    return 0;
}
