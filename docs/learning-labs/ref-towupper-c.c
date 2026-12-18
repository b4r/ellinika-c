#include <stdio.h>
#include <wctype.h>
int main(void) {
    if (!(towupper(L'a') == L'A')) return 1;
    puts("ok");
    return 0;
}
