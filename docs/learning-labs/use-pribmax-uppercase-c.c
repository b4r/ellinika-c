#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBMAX
    uintmax_t value = 42;
    printf("%#" PRIBMAX "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
