#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast8_t value;
    if (sscanf("0x2a", "%" SCNiFAST8, &value) != 1)
        return 1;
    printf("%" PRIdFAST8 "\n", value);
    return 0;
}
