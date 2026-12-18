#include <stdio.h>
#include <math.h>
int main(void) {
    if (!((fpclassify(0.0)) == FP_ZERO)) return 1;
    puts("ok");
    return 0;
}
