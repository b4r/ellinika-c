#include <stdio.h>
#include <math.h>

int main(void) {
    puts(isinf(HUGE_VALF) ? "infinite" : "finite");
    return 0;
}
