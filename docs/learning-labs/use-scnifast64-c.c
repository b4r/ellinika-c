#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast64_t value;
    if (sscanf("0x2a", "%" SCNiFAST64, &value) != 1)
        return 1;
    printf("%" PRIdFAST64 "\n", value);
    return 0;
}
