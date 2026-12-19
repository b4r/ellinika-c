#include <stdio.h>
#include <float.h>

int main(void) {
    double value = DBL_TRUE_MIN;
    printf("%d\n", value > 0 && value <= DBL_MIN);
    return 0;
}
