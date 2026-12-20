#include <stdio.h>
#include <math.h>

int main(void) {
    puts(fpclassify(NAN) == FP_NAN ? "yes" : "no");
    return 0;
}
