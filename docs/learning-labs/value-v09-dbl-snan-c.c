#include <stdio.h>
#include <float.h>

int main(void) {
    size_t width = sizeof(DBL_SNAN);
    printf("%d\n", width == sizeof(double));
    return 0;
}
