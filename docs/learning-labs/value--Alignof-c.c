#include <stdio.h>

int main(void) {
    size_t width = _Alignof(int);
    printf("%d\n", width > 0);
    return 0;
}
