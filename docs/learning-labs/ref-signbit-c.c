#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(signbit(-1.0))) return 1;
    puts("ok");
    return 0;
}
