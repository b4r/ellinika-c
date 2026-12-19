#include <stdio.h>
#include <stdint.h>

int main(void) {
    int width = UINT_LEAST16_WIDTH;
    printf("%d\n", width >= 16);
    return 0;
}
