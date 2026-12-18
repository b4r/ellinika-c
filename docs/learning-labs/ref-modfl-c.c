#include <stdio.h>
#include <math.h>
int main(void) {
    long double whole;
    long double part = modfl(-3.5L, &whole);
    if (part != -0.5 || whole != -3) return 1;
    puts("ok");
    return 0;
}
