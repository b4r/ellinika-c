#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isalnum('A'), !!isalnum('!'));
    return 0;
}
