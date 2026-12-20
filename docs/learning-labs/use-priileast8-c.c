#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least8_t value = -42;
    printf("%" PRIiLEAST8 "\n", value);
    return 0;
}
