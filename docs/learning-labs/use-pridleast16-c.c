#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least16_t value = -42;
    printf("%" PRIdLEAST16 "\n", value);
    return 0;
}
