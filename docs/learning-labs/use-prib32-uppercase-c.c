#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIB32
    uint32_t value = 42;
    printf("%#" PRIB32 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
