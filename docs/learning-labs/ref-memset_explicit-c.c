#include <stdio.h>
#include <string.h>
int main(void) {
    char b[] = "abc";
    if (!(memset_explicit(b, 0, sizeof b) == b && b[1] == 0)) return 1;
    puts("ok");
    return 0;
}
