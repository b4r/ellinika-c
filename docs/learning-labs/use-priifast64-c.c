#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast64_t value = -42;
    printf("%" PRIiFAST64 "\n", value);
    return 0;
}
