#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswspace(L'\n'), !!iswspace(L'A'));
    return 0;
}
