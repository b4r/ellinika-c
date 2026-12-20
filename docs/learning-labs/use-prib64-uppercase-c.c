#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIB64
    uint64_t value = 42;
    printf("%#" PRIB64 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
