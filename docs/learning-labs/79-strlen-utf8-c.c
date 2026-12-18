#include <stdio.h>
#include <string.h>
int main(void) {
    const char text[] = "\xCE\xB1";
    printf("%zu\n", strlen(text));
    return 0;
}
