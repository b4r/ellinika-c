#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast8_t value = 42;
    printf("%" PRIuFAST8 "\n", value);
    return 0;
}
