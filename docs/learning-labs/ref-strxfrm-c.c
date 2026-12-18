#include <stdio.h>
#include <string.h>
int main(void) {
    char key[8];
    if (!(strxfrm(key, "abc", 8) < 8)) return 1;
    puts("ok");
    return 0;
}
