#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

int main(void) {
    char buffer[MB_LEN_MAX];
    int length = wctomb(buffer, L'A');
    printf("%d\n", length);
    return 0;
}
