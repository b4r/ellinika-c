#include <stdio.h>
#include <uchar.h>

int main(void) {
    char32_t data[] = U"AB";
    printf("%zu\n", sizeof data / sizeof data[0] - 1);
    return 0;
}
