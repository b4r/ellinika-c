#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswupper(L'A'), !!iswupper(L'a'));
    return 0;
}
