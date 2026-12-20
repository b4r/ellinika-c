#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint8_t value = 42;
    printf("%" PRIX8 "\n", value);
    return 0;
}
