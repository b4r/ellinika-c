#include <stdio.h>
#include <math.h>
int main(void) {
    float whole;
    float part = modff(-3.5f, &whole);
    if (part != -0.5 || whole != -3) return 1;
    puts("ok");
    return 0;
}
