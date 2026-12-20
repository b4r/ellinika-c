#include <stdio.h>
#include <math.h>
#include <inttypes.h>

int main(void) {
#ifdef FP_INT_TOWARDZERO
    intmax_t value = fromfp(2.5, FP_INT_TOWARDZERO, 8);
    printf("%" PRIdMAX "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
