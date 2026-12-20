#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint32_t value;
    if (sscanf("101010", "%" SCNb32, &value) != 1)
        return 1;
    printf("%" PRIu32 "\n", value);
    return 0;
}
