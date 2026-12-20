#include <stdio.h>
#include <math.h>

int main(void) {
    puts(ilogb(NAN) == FP_ILOGBNAN ? "yes" : "no");
    return 0;
}
