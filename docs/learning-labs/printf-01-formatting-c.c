#include <stdio.h>
#include <stddef.h>
int main(void) {
    unsigned int value = 42u;
    size_t count = 5;
    printf("decimal: %u\nhex: %#x\noctal: %#o\n", value, value, value);
    printf("objects: %zu, progress: 75%%\n", count);
    return 0;
}
