#include <stdio.h>
#include <string.h>
int main(void) {
    char s[] = "abc";
    if (!(memchr(s, 'b', 3) == s + 1)) return 1;
    puts("ok");
    return 0;
}
