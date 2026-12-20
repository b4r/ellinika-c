#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBLEAST32
    uint_least32_t value = 42;
    printf("%#" PRIBLEAST32 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
