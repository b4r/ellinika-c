#include <stdio.h>
#include <stdint.h>
int main(void) {
    int_least16_t k = INT16_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
