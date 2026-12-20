#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIB8
    uint8_t value = 42;
    printf("%#" PRIB8 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
