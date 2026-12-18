#include <stdio.h>
#include <math.h>
int main(void) {
    double whole;
    double part = modf(-3.5, &whole);
    if (part != -0.5 || whole != -3) return 1;
    puts("ok");
    return 0;
}
