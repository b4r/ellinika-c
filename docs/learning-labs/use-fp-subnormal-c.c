#include <stdio.h>
#include <math.h>
#include <float.h>

int main(void) {
    puts(fpclassify(DBL_TRUE_MIN) == FP_SUBNORMAL ? "yes" : "no");
    return 0;
}
