#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast8_t value;
    if (sscanf("2a", "%" SCNxFAST8, &value) != 1)
        return 1;
    printf("%" PRIuFAST8 "\n", value);
    return 0;
}
