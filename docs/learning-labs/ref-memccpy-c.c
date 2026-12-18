#include <stdio.h>
#include <string.h>
int main(void) {
    char b[3];
    if (!(memccpy(b, "a:b", ':', 3) == b + 2 && b[1] == ':')) return 1;
    puts("ok");
    return 0;
}
