#include <stdio.h>
#include <limits.h>

int main(void) {
    int width = USHRT_WIDTH;
    printf("%d\n", width >= 8);
    return 0;
}
