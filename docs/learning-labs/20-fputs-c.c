#include <stdio.h>
int main(void) {
    if (fputs("red", stdout) == EOF) return 1;
    if (fputs("!\n", stdout) == EOF) return 1;
    return 0;
}
