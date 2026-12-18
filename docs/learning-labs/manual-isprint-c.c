#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isprint(' '), !!isprint('\n'));
    return 0;
}
