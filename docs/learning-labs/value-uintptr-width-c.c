#include <stdio.h>
#include <stdint.h>

int main(void) {
    int width = UINTPTR_WIDTH;
    printf("%d\n", width >= 8);
    return 0;
}
