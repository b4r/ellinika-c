#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least64_t value;
    if (sscanf("101010", "%" SCNbLEAST64, &value) != 1)
        return 1;
    printf("%" PRIuLEAST64 "\n", value);
    return 0;
}
