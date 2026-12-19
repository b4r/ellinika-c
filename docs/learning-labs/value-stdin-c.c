#include <stdio.h>

int main(void) {
    int code = fgetc(stdin);
    if (code == EOF) return 1;
    printf("%c\n", code);
    return 0;
}
