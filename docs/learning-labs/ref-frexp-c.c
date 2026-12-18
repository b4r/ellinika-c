#include <stdio.h>
#include <math.h>
int main(void) {
    int power;
    double part = frexp(12.0, &power);
    if (part != 0.75 || power != 4) return 1;
    puts("ok");
    return 0;
}
