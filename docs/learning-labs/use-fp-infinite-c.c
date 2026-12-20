#include <stdio.h>
#include <math.h>

int main(void) {
    puts(fpclassify(INFINITY) == FP_INFINITE ? "yes" : "no");
    return 0;
}
