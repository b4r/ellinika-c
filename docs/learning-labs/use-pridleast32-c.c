#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least32_t value = -42;
    printf("%" PRIdLEAST32 "\n", value);
    return 0;
}
