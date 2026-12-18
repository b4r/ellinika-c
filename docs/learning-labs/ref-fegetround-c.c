#include <stdio.h>
#include <fenv.h>
int main(void) {
    int direction = fegetround();
    if (!(direction >= 0 && fesetround(direction) == 0)) return 1;
    puts("ok");
    return 0;
}
