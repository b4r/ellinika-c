#include <stdio.h>
#include <string.h>
int main(void) {
    const char *s = "banana";
    const char *p = strchr(s, 'n');
    if (!p) return 1;
    puts(p);
}
