#include <stdio.h>
#include <uchar.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    char16_t u;
    if (!(mbrtoc16(&u, "A", 1, &st) == 1 && u == 'A')) return 1;
    puts("ok");
    return 0;
}
