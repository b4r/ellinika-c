#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast16_t value;
    if (sscanf("101010", "%" SCNbFAST16, &value) != 1)
        return 1;
    printf("%" PRIuFAST16 "\n", value);
    return 0;
}
