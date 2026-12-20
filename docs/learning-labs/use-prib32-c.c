#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint32_t value = 42;
    printf("%#" PRIb32 "\n", value);
    return 0;
}
