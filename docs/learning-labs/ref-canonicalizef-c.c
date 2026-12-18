#include <stdio.h>
#include <math.h>
int main(void) {
    float a = 1, b;
    if (canonicalizef(&b, &a) || b != 1) return 1;
    puts("ok");
    return 0;
}
