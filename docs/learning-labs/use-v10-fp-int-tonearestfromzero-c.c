#include <stdio.h>
#include <math.h>
#include <inttypes.h>

int main(void) {
#ifdef FP_INT_TONEARESTFROMZERO
    intmax_t value = fromfp(2.5, FP_INT_TONEARESTFROMZERO, 8);
    printf("%" PRIdMAX "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
