#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast32_t value = -42;
    printf("%" PRIiFAST32 "\n", value);
    return 0;
}
