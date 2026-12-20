#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint16_t value = 42;
    printf("%" PRIx16 "\n", value);
    return 0;
}
