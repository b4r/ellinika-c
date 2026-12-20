#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint64_t value;
    if (sscanf("52", "%" SCNo64, &value) != 1)
        return 1;
    printf("%" PRIu64 "\n", value);
    return 0;
}
