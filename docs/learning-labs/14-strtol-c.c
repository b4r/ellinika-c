#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    char *end;
    errno = 0;
    long n = strtol("123xyz", &end, 10);
    if (errno == ERANGE) return 1;
    printf("%ld %s\n", n, end);
}
