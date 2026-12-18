#include <stdio.h>
#include <stdint.h>
int main(void) {
    uintmax_t k = UINTMAX_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
