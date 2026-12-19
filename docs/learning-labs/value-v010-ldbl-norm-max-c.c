#include <stdio.h>
#include <float.h>

int main(void) {
    long double limit = LDBL_NORM_MAX;
    long double value = limit / 2;
    printf("%d\n", value < limit && value > 0);
    return 0;
}
