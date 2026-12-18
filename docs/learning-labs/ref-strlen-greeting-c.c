#include <stdio.h>
#include <string.h>
int main(void) {
    const char *s = u8"γειά";
    printf("%zu bytes\n", strlen(s));
    return 0;
}
