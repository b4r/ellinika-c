#include <stdio.h>
#include <stddef.h>

int main(void) {
    int data[] = {2, 4, 6};
    size_t count = sizeof data / sizeof data[0];
    printf("%zu\n", count);
    return 0;
}
