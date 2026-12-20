#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBFAST64
    uint_fast64_t value = 42;
    printf("%#" PRIBFAST64 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
