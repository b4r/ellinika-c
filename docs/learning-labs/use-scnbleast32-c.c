#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least32_t value;
    if (sscanf("101010", "%" SCNbLEAST32, &value) != 1)
        return 1;
    printf("%" PRIuLEAST32 "\n", value);
    return 0;
}
