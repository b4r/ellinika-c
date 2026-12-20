#include <stdio.h>
#include <math.h>

int main(void) {
    puts(fpclassify(1.0) == FP_NORMAL ? "yes" : "no");
    return 0;
}
