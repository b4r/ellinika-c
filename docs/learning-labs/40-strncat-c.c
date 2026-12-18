#include <stdio.h>
#include <string.h>
int main(void) {
    char s[12] = "A";
    strncat(s, "BCD", 2);
    puts(s);
}
