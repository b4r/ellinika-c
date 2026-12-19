#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

int main(void) {
    errno = 0;
    long value = strtol("42", NULL, 10);
    printf("%ld %d\n", value, errno == 0);
    return 0;
}
