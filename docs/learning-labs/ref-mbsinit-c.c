#include <stdio.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    if (!(mbsinit(&st))) return 1;
    puts("ok");
    return 0;
}
