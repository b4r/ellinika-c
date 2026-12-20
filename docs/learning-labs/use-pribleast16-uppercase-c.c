#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBLEAST16
    uint_least16_t value = 42;
    printf("%#" PRIBLEAST16 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
