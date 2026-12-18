#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(d64div(4.0DL, 2.0DL) == 2)) return 1;
    puts("ok");
    return 0;
}
