#include <stdio.h>
#include <stdint.h>

int main(void) {
    int width = UINT64_WIDTH;
    printf("%d\n", width >= 64);
    return 0;
}
