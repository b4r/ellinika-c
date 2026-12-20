#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast8_t value = -42;
    printf("%" PRIdFAST8 "\n", value);
    return 0;
}
