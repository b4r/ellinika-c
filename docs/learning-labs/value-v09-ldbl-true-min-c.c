#include <stdio.h>
#include <float.h>

int main(void) {
    long double value = LDBL_TRUE_MIN;
    printf("%d\n", value > 0 && value <= LDBL_MIN);
    return 0;
}
