#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBLEAST64
    uint_least64_t value = 42;
    printf("%#" PRIBLEAST64 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
