#include <stdio.h>
#include <stdlib.h>
int main(void) {
    void *p = aligned_alloc(_Alignof(double), sizeof(double));
    if (!p) return 1;
    free_aligned_sized(p, _Alignof(double), sizeof(double));
    puts("ok");
    return 0;
}
