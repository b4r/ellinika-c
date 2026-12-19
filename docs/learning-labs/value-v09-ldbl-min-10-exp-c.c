#include <stdio.h>
#include <float.h>

int main(void) {
    int exponent = LDBL_MIN_10_EXP;
    printf("%d\n", exponent < 0);
    return 0;
}
