#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned char value = (unsigned char)(UCHAR_MAX >> 3);
    printf("%llu\n", (unsigned long long)stdc_first_leading_one_uc(value));
    return 0;
}
