#include <stdio.h>
#include <string.h>
int main(void) {
    printf("%zu\n", strspn("123abc", "0123456789"));
}
