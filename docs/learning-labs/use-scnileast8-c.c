#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least8_t value;
    if (sscanf("0x2a", "%" SCNiLEAST8, &value) != 1)
        return 1;
    printf("%" PRIdLEAST8 "\n", value);
    return 0;
}
