#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast16_t value = 42;
    printf("%#" PRIbFAST16 "\n", value);
    return 0;
}
