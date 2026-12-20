#include <stdio.h>
#include <math.h>

int main(void) {
    puts(isinf(INFINITY) ? "infinite" : "finite");
    return 0;
}
