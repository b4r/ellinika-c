#include <stdio.h>
#include <stdint.h>

int main(void) {
    int number = 9;
    void *data = &number;
    uintptr_t value = (uintptr_t)data;
    printf("%d\n", (void *)value == data);
    return 0;
}
