#include <stdio.h>
#include <float.h>

int main(void) {
    double value = 1 + DBL_EPSILON;
    printf("%d\n", value > 1);
    return 0;
}
