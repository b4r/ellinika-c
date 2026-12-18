#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    char *end; errno = 0;
    unsigned long n = strtoul("FF!", &end, 16);
    if (errno || end[0] != '!') return 1;
    printf("%lu\n", n);
}
