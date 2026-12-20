#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint32_t value = 42;
    printf("%" PRIo32 "\n", value);
    return 0;
}
