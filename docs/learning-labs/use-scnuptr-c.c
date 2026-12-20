#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintptr_t value;
    if (sscanf("42", "%" SCNuPTR, &value) != 1)
        return 1;
    printf("%" PRIuPTR "\n", value);
    return 0;
}
