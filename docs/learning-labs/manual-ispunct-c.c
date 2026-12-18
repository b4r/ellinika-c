#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!ispunct('!'), !!ispunct('A'));
    return 0;
}
