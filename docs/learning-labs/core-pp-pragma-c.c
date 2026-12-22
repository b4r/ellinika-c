#include <stdio.h>
#include <fenv.h>

int main(void) {
#ifdef USE_STDC_PRAGMA
#pragma STDC FP_CONTRACT OFF
#endif
    double x = 1.5;
    printf("%.1f\n", x * 2.0 + 1.0);
    return 0;
}
