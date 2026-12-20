#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_fast64_t value = 42;
    printf("%#" PRIbFAST64 "\n", value);
    return 0;
}
