#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isblank(' '), !!isblank('\n'));
    return 0;
}
