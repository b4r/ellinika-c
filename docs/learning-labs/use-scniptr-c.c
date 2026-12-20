#include <stdio.h>
#include <inttypes.h>

int main(void) {
    intptr_t value;
    if (sscanf("0x2a", "%" SCNiPTR, &value) != 1)
        return 1;
    printf("%" PRIdPTR "\n", value);
    return 0;
}
