#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast32_t value;
    if (sscanf("42", "%" SCNuFAST32, &value) != 1)
        return 1;
    printf("%" PRIuFAST32 "\n", value);
    return 0;
}
