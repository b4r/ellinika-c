#include <stdio.h>

int main(void) {
    if (fputs("warning\n", stderr) == EOF) return 1;
    puts("result");
    return 0;
}
