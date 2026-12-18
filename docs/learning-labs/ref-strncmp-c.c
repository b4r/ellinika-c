#include <stdio.h>
#include <string.h>
int main(void) {
    if (!(strncmp("abc", "abd", 2) == 0)) return 1;
    puts("ok");
    return 0;
}
