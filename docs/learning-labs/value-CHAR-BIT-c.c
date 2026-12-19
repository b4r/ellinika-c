#include <stdio.h>
#include <limits.h>

int main(void) {
    size_t width = sizeof(unsigned char) * CHAR_BIT;
    printf("%d\n", width >= 8);
    return 0;
}
