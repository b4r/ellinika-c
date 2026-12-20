#include <stdio.h>
#include <math.h>

int main(void) {
    puts(ilogb(0.0) == FP_ILOGB0 ? "yes" : "no");
    return 0;
}
