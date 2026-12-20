#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least64_t value = -42;
    printf("%" PRIiLEAST64 "\n", value);
    return 0;
}
