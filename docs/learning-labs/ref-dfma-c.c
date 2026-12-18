#include <stdio.h>
#include <tgmath.h>
int main(void) {
    if (!(dfma(4.0L, 2.0L, 1.0L) == 9)) return 1;
    puts("ok");
    return 0;
}
