#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(d64fma(4.0DL, 2.0DL, 1.0DL) == 9)) return 1;
    puts("ok");
    return 0;
}
