#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(llquantexp(1.0DD) == -1)) return 1;
    puts("ok");
    return 0;
}
