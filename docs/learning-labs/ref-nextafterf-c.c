#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(nextafterf(1.0f, 2.0f) > 1)) return 1;
    puts("ok");
    return 0;
}
