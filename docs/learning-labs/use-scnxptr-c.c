#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintptr_t value;
    if (sscanf("2a", "%" SCNxPTR, &value) != 1)
        return 1;
    printf("%" PRIuPTR "\n", value);
    return 0;
}
