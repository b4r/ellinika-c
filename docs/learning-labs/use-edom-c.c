#include <stdio.h>
#include <errno.h>
#include <math.h>

int main(void) {
    errno = 0;
    volatile double value = -1.0;
    (void)sqrt(value);
    int status = errno;
    puts(status == EDOM ? "domain" : "no domain code");
    return 0;
}
