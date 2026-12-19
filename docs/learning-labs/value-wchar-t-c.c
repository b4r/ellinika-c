#include <stdio.h>
#include <wchar.h>

int main(void) {
    wchar_t data[] = L"AB";
    printf("%zu\n", sizeof data / sizeof data[0] - 1);
    return 0;
}
