#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast8_t value = 42;
    printf("%" PRIxFAST8 "\n", value);
    return 0;
}
