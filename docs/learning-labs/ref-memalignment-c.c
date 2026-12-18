#include <stdio.h>
#include <stdlib.h>
int main(void) {
    double a = 0;
    if (!(memalignment(&a) >= _Alignof(double))) return 1;
    puts("ok");
    return 0;
}
