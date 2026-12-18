#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(13);
    printf("%llu\n", (unsigned long long)stdc_bit_width_ui(value));
    return 0;
}
