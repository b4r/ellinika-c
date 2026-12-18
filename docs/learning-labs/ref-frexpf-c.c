#include <stdio.h>
#include <math.h>
int main(void) {
    int power;
    float part = frexpf(12.0f, &power);
    if (part != 0.75 || power != 4) return 1;
    puts("ok");
    return 0;
}
