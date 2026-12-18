#include <stdio.h>
#include <stddef.h>
int main(void) {
    struct pair { char a; int b; };
    if (offsetof(struct pair, b) < sizeof(char)) return 1;
    puts("ok");
    return 0;
}
