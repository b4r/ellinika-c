#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast16_t value = -42;
    printf("%" PRIdFAST16 "\n", value);
    return 0;
}
