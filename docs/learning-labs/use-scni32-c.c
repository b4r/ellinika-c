#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int32_t value;
    if (sscanf("0x2a", "%" SCNi32, &value) != 1)
        return 1;
    printf("%" PRId32 "\n", value);
    return 0;
}
