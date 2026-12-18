#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(dmul(4.0L, 2.0L) == 8)) return 1;
    puts("ok");
    return 0;
}
