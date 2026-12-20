#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBFAST32
    uint_fast32_t value = 42;
    printf("%#" PRIBFAST32 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
