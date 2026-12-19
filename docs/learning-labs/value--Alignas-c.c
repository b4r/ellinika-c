#include <stdio.h>

int main(void) {
    _Alignas(double) unsigned char buffer[sizeof(double)];
    printf("%d\n", sizeof buffer == sizeof(double));
    return 0;
}
