#include <stdio.h>
int main(void) {
    if (fputc('Z', stdout) == EOF) return 1;
    if (fputc('\n', stdout) == EOF) return 1;
}
