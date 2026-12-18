#include <stdio.h>
#include <string.h>
int main(void) {
    char dest[5] = {0};
    strncpy(dest, "abc", sizeof dest);
    printf("%s\n", dest);
}
