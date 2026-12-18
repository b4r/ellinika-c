#include <stdio.h>
#include <stdckdint.h>
int main(void) {
    int r;
    if (!(!ckd_sub(&r, 7, 2) && r == 5)) return 1;
    puts("ok");
    return 0;
}
