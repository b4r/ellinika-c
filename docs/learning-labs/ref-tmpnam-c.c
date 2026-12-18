#include <stdio.h>
int main(void) {
    char b[L_tmpnam];
    if (!(tmpnam(b) != NULL && b[0] != 0)) return 1;
    puts("ok");
    return 0;
}
