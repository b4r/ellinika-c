#include <errno.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    const char *p = strerror(EDOM);
    printf("%d\n", p != NULL && p[0] != '\0');
}
