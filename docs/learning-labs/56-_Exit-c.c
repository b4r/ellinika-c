#include <stdio.h>
#include <stdlib.h>
int main(void) {
    if (fputs("visible\n", stdout) == EOF) return 1;
    if (fflush(stdout) != 0) return 1;
    _Exit(EXIT_SUCCESS);
}
