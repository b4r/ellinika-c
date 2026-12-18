#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    char *end; errno = 0;
    double x = strtod("2.5x", &end);
    if (errno || *end != 'x') return 1;
    printf("%.1f\n", x);
}
