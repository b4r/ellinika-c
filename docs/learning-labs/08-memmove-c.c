#include <stdio.h>
#include <string.h>
int main(void) {
    char text[8] = "abcde";
    memmove(text + 1, text, 6);
    printf("%s\n", text);
}
