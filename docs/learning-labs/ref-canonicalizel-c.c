#include <stdio.h>
#include <math.h>
int main(void) {
    long double a = 1, b;
    if (canonicalizel(&b, &a) || b != 1) return 1;
    puts("ok");
    return 0;
}
