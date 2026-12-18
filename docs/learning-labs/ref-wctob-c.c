#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(wctob(L'A') == 'A')) return 1;
    puts("ok");
    return 0;
}
