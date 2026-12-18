#include <stdio.h>
#include <stdint.h>
int main(void) {
    intmax_t k = INTMAX_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
