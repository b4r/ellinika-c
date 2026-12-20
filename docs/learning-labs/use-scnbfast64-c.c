#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast64_t value;
    if (sscanf("101010", "%" SCNbFAST64, &value) != 1)
        return 1;
    printf("%" PRIuFAST64 "\n", value);
    return 0;
}
