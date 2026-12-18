#include <errno.h>
#include <stdio.h>
int main(void) {
    errno = EDOM;
    perror("demo");
}
