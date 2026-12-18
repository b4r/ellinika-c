#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(fdiv(4.0, 2.0) == 2)) return 1;
    puts("ok");
    return 0;
}
