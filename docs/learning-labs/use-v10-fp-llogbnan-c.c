#include <stdio.h>
#include <math.h>

int main(void) {
    puts(llogb(NAN) == FP_LLOGBNAN ? "yes" : "no");
    return 0;
}
