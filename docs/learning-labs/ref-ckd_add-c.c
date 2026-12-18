#include <stdio.h>
#include <stdckdint.h>
int main(void) {
    int r;
    if (!(!ckd_add(&r, 7, 2) && r == 9)) return 1;
    puts("ok");
    return 0;
}
