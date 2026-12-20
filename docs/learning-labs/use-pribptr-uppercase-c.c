#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIBPTR
    uintptr_t value = 42;
    printf("%#" PRIBPTR "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
