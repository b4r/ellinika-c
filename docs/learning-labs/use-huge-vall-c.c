#include <stdio.h>
#include <math.h>

int main(void) {
    puts(isinf(HUGE_VALL) ? "infinite" : "finite");
    return 0;
}
