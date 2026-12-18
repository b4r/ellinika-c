#include <stdio.h>
#include <stdckdint.h>
#include <limits.h>
int main(void) {
    int sum;
    if (!ckd_add(&sum, INT_MAX, 1)) return 1;
    puts("overflow");
    return 0;
}
