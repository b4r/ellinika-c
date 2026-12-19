#include <stdio.h>
#include <float.h>

int main(void) {
    double limit = DBL_MAX;
    double value = limit / 2;
    printf("%d\n", value < limit && value > 0);
    return 0;
}
