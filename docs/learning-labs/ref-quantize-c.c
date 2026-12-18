#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(quantize(1.0DD, 2.0DD) == 1.0DD)) return 1;
    puts("ok");
    return 0;
}
