#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint32_t value = 42;
    printf("%" PRIX32 "\n", value);
    return 0;
}
