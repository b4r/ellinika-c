#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(void) {
    char *p = strdup("abc");
    if (!p) return 1;
    int same = strcmp(p, "abc") == 0;
    free(p);
    if (!(same)) return 1;
    puts("ok");
    return 0;
}
