#include <stdio.h>
#include <float.h>

int main(void) {
    long double value = 1 + LDBL_EPSILON;
    printf("%d\n", value > 1);
    return 0;
}
