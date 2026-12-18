#include <stdio.h>
#include <stdckdint.h>
int main(void) {
    int r;
    if (!(!ckd_mul(&r, 7, 2) && r == 14)) return 1;
    puts("ok");
    return 0;
}
