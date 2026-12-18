#include <stdio.h>
#include <string.h>
int main(void) {
    const char *p = strstr("pineapple", "apple");
    if (!p) return 1;
    puts(p);
}
