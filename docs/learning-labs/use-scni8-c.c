#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int8_t value;
    if (sscanf("0x2a", "%" SCNi8, &value) != 1)
        return 1;
    printf("%" PRId8 "\n", value);
    return 0;
}
