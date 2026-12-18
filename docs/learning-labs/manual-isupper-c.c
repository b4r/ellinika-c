#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isupper('A'), !!isupper('a'));
    return 0;
}
