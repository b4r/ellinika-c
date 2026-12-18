#include <stdio.h>
#include <stdlib.h>
int main(void) {
    void *p = aligned_alloc(_Alignof(double), sizeof(double));
    if (!p) return 1;
    free(p);
    puts("ok");
    return 0;
}
