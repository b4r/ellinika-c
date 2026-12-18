#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswdigit(L'7'), !!iswdigit(L'A'));
    return 0;
}
