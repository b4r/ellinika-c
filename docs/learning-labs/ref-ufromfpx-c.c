#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(ufromfpx(3.75, FP_INT_DOWNWARD, 8) == 3)) return 1;
    puts("ok");
    return 0;
}
