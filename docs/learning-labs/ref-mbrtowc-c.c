#include <stdio.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    wchar_t u;
    if (!(mbrtowc(&u, "A", 1, &st) == 1 && u == 'A')) return 1;
    puts("ok");
    return 0;
}
