#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(7);
    printf("%llu\n", (unsigned long long)stdc_trailing_ones_ui(value));
    return 0;
}
