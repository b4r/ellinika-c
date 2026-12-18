#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(ufromfpxl(3.75L, FP_INT_DOWNWARD, 8) == 3)) return 1;
    puts("ok");
    return 0;
}
