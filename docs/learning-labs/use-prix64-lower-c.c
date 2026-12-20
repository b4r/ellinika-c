#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint64_t value = 42;
    printf("%" PRIx64 "\n", value);
    return 0;
}
