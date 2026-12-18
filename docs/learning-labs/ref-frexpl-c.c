#include <stdio.h>
#include <math.h>
int main(void) {
    int power;
    long double part = frexpl(12.0L, &power);
    if (part != 0.75 || power != 4) return 1;
    puts("ok");
    return 0;
}
