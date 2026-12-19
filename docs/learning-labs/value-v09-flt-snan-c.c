#include <stdio.h>
#include <float.h>

int main(void) {
    size_t width = sizeof(FLT_SNAN);
    printf("%d\n", width == sizeof(float));
    return 0;
}
