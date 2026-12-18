#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(samequantum(1.0DD, 2.0DD) != 0)) return 1;
    puts("ok");
    return 0;
}
