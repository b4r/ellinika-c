#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint16_t value;
    if (sscanf("52", "%" SCNo16, &value) != 1)
        return 1;
    printf("%" PRIu16 "\n", value);
    return 0;
}
