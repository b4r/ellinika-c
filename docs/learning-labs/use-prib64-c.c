#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint64_t value = 42;
    printf("%#" PRIb64 "\n", value);
    return 0;
}
