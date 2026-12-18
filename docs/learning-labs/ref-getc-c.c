#include <stdio.h>
int main(void) {
    int v = getc(stdin);
    if (v != 'A') return 1;
    puts("ok");
    return 0;
}
