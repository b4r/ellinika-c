#include <stdio.h>
#include <limits.h>

int main(void) {
    int width = ULLONG_WIDTH;
    printf("%d\n", width >= 8);
    return 0;
}
