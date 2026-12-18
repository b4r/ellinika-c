#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(isinf(INFINITY))) return 1;
    puts("ok");
    return 0;
}
