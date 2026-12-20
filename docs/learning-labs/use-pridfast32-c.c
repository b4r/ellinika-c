#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast32_t value = -42;
    printf("%" PRIdFAST32 "\n", value);
    return 0;
}
