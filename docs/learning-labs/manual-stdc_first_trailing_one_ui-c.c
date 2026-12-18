#include <stdbit.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    unsigned int value = (unsigned int)(8);
    printf("%llu\n", (unsigned long long)stdc_first_trailing_one_ui(value));
    return 0;
}
