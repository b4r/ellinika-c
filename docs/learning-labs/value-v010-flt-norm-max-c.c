#include <stdio.h>
#include <float.h>

int main(void) {
    float limit = FLT_NORM_MAX;
    float value = limit / 2;
    printf("%d\n", value < limit && value > 0);
    return 0;
}
