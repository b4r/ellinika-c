#include <stdio.h>
int main(void) {
    int v = putc('A', stdout);
    if (v != 'A') return 1;
    return 0;
}
