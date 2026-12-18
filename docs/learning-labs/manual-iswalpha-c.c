#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswalpha(L'A'), !!iswalpha(L'7'));
    return 0;
}
