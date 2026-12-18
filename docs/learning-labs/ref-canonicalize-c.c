#include <stdio.h>
#include <math.h>
int main(void) {
    double a = 1, b;
    if (canonicalize(&b, &a) || b != 1) return 1;
    puts("ok");
    return 0;
}
