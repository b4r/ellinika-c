#include <stdio.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    if (!(mbrlen("A", 1, &st) == 1)) return 1;
    puts("ok");
    return 0;
}
