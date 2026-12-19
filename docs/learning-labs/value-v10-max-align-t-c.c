#include <stdio.h>
#include <stddef.h>

int main(void) {
    max_align_t buffer;
    printf("%d\n", _Alignof(max_align_t) >= _Alignof(double) && sizeof buffer > 0);
    return 0;
}
