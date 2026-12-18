#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(ufromfpxf(3.75f, FP_INT_DOWNWARD, 8) == 3)) return 1;
    puts("ok");
    return 0;
}
