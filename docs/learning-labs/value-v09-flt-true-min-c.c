#include <stdio.h>
#include <float.h>

int main(void) {
    float value = FLT_TRUE_MIN;
    printf("%d\n", value > 0 && value <= FLT_MIN);
    return 0;
}
