#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_fast64_t count = 40;
    count += 2;
    printf("%ju\n", (uintmax_t)count);
    return 0;
}
