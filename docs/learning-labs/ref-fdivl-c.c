#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(fdivl(4.0L, 2.0L) == 2)) return 1;
    puts("ok");
    return 0;
}
