#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(d32add(4.0DL, 2.0DL) == 6)) return 1;
    puts("ok");
    return 0;
}
