#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least16_t value;
    if (sscanf("0x2a", "%" SCNiLEAST16, &value) != 1)
        return 1;
    printf("%" PRIdLEAST16 "\n", value);
    return 0;
}
