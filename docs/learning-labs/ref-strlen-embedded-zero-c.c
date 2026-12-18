#include <stdio.h>
#include <string.h>
int main(void) {
    const char s[] = "abc\0xyz";
    printf("%zu %zu\n", strlen(s), sizeof s);
    return 0;
}
