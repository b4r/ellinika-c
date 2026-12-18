#include <stdio.h>
#include <string.h>
int main(void) {
    const char *p = strpbrk("rhythm", "aeiouy");
    if (!p) return 1;
    puts(p);
}
