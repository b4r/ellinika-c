#include <stdio.h>
#include <inttypes.h>

int main(void) {
    intptr_t value = -42;
    printf("%" PRIiPTR "\n", value);
    return 0;
}
