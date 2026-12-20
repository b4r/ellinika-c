#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBFAST8
    uint_fast8_t value = 42;
    printf("%#" PRIBFAST8 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
