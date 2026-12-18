#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(btowc('A') == L'A')) return 1;
    puts("ok");
    return 0;
}
