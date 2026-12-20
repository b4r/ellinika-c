#include <stdio.h>
#include <math.h>

int main(void) {
    puts(isinf(HUGE_VAL) ? "infinite" : "finite");
    return 0;
}
