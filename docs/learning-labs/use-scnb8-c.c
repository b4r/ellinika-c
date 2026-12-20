#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint8_t value;
    if (sscanf("101010", "%" SCNb8, &value) != 1)
        return 1;
    printf("%" PRIu8 "\n", value);
    return 0;
}
