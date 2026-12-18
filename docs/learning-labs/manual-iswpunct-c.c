#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswpunct(L'!'), !!iswpunct(L'A'));
    return 0;
}
