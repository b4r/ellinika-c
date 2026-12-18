#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(dsqrt(4.0L) == 2)) return 1;
    puts("ok");
    return 0;
}
