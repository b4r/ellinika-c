#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least8_t value = 42;
    printf("%#" PRIbLEAST8 "\n", value);
    return 0;
}
