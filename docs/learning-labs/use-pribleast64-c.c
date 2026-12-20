#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least64_t value = 42;
    printf("%#" PRIbLEAST64 "\n", value);
    return 0;
}
