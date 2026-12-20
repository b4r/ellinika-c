#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least16_t value;
    if (sscanf("101010", "%" SCNbLEAST16, &value) != 1)
        return 1;
    printf("%" PRIuLEAST16 "\n", value);
    return 0;
}
