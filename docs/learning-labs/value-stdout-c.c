#include <stdio.h>

int main(void) {
    if (fputs("hello\n", stdout) == EOF) return 1;
    return 0;
}
