#include <stdio.h>
#include <string.h>
int main(void) {
    char src[] = "cat", dst[4];
    memcpy(dst, src, sizeof src);
    printf("%s\n", dst);
}
