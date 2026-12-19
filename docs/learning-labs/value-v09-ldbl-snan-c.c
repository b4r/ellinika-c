#include <stdio.h>
#include <float.h>

int main(void) {
    size_t width = sizeof(LDBL_SNAN);
    printf("%d\n", width == sizeof(long double));
    return 0;
}
