#include <stdio.h>
#include <stdint.h>

int main(void) {
    int width = INT_LEAST32_WIDTH;
    printf("%d\n", width >= 32);
    return 0;
}
