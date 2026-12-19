#include <stdio.h>
#include <stdint.h>

int main(void) {
    int width = UINT_LEAST8_WIDTH;
    printf("%d\n", width >= 8);
    return 0;
}
