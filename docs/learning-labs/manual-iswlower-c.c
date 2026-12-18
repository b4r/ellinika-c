#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswlower(L'a'), !!iswlower(L'A'));
    return 0;
}
