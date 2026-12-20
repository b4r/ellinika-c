#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (quantum(1.0DD) != 0.1DD) return 1;
    if (quantum(1.00DD) != 0.01DD) return 1;
    puts("ok");
    return 0;
}
