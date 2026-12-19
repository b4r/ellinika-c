#include <stdio.h>

int main(void) {
    FILE *stream = stdout;
    if (fputs("hello\n", stream) == EOF) return 1;
    return 0;
}
