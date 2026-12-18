#include <stdio.h>
#include <uchar.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    char32_t u;
    if (!(mbrtoc32(&u, "A", 1, &st) == 1 && u == 'A')) return 1;
    puts("ok");
    return 0;
}
