#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswgraph(L'A'), !!iswgraph(L' '));
    return 0;
}
