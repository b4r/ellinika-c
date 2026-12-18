#include <stdio.h>
#include <string.h>
int main(void) {
    const char *p = strrchr("banana", 'a');
    if (!p) return 1;
    puts(p);
}
