#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast8_t value = 42;
    printf("%#" PRIbFAST8 "\n", value);
    return 0;
}
