#include <stdio.h>
#include <math.h>

int main(void) {
    puts(llogb(0.0) == FP_LLOGB0 ? "yes" : "no");
    return 0;
}
