#include <stdio.h>
#include <math.h>

int main(void) {
    puts(fpclassify(0.0) == FP_ZERO ? "yes" : "no");
    return 0;
}
