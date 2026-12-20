#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintptr_t value;
    if (sscanf("52", "%" SCNoPTR, &value) != 1)
        return 1;
    printf("%" PRIuPTR "\n", value);
    return 0;
}
