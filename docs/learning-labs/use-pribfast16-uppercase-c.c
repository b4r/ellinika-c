#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBFAST16
    uint_fast16_t value = 42;
    printf("%#" PRIBFAST16 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
