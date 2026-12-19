#include <stdio.h>
#include <uchar.h>

int main(void) {
    char8_t data[] = u8"AB";
    printf("%zu\n", sizeof data / sizeof data[0] - 1);
    return 0;
}
