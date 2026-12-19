#include <stdio.h>
#include <stddef.h>

int main(void) {
    int data[5];
    ptrdiff_t step = &data[1] - &data[4];
    printf("%td\n", step);
    return 0;
}
