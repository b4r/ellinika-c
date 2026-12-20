#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBLEAST8
    uint_least8_t value = 42;
    printf("%#" PRIBLEAST8 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
