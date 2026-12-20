#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least16_t value = 42;
    printf("%" PRIxLEAST16 "\n", value);
    return 0;
}
