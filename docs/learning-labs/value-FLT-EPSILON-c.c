#include <stdio.h>
#include <float.h>

int main(void) {
    float value = 1 + FLT_EPSILON;
    printf("%d\n", value > 1);
    return 0;
}
