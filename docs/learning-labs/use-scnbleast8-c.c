#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least8_t value;
    if (sscanf("101010", "%" SCNbLEAST8, &value) != 1)
        return 1;
    printf("%" PRIuLEAST8 "\n", value);
    return 0;
}
