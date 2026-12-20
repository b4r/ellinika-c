#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint16_t value;
    if (sscanf("101010", "%" SCNb16, &value) != 1)
        return 1;
    printf("%" PRIu16 "\n", value);
    return 0;
}
