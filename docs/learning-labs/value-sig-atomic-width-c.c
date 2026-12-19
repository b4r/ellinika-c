#include <stdio.h>
#include <stdint.h>

int main(void) {
    int width = SIG_ATOMIC_WIDTH;
    printf("%d\n", width >= 8);
    return 0;
}
