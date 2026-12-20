#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

int main(void) {
    char text[sizeof(long) * CHAR_BIT + 1];
    memset(text, '9', sizeof(text) - 1);
    text[sizeof(text) - 1] = '\0';
    errno = 0;
    (void)strtol(text, NULL, 10);
    puts(errno == ERANGE ? "range" : "ok");
    return 0;
}
