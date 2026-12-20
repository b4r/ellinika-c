#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least64_t value;
    if (sscanf("0x2a", "%" SCNiLEAST64, &value) != 1)
        return 1;
    printf("%" PRIdLEAST64 "\n", value);
    return 0;
}
