#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintptr_t value = 42;
    printf("%" PRIuPTR "\n", value);
    return 0;
}
