#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast32_t value = 42;
    printf("%#" PRIbFAST32 "\n", value);
    return 0;
}
