#include <stdio.h>
#include <float.h>

int main(void) {
    long double value = LDBL_MIN;
    printf("%d\n", value > 0 && value < 1);
    return 0;
}
