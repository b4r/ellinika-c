#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast16_t value;
    if (sscanf("0x2a", "%" SCNiFAST16, &value) != 1)
        return 1;
    printf("%" PRIdFAST16 "\n", value);
    return 0;
}
