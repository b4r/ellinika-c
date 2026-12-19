#include <stdio.h>
#include <uchar.h>

int main(void) {
    char16_t data[] = u"AB";
    printf("%zu\n", sizeof data / sizeof data[0] - 1);
    return 0;
}
