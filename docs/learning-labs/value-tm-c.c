#include <stdio.h>
#include <time.h>

int main(void) {
    struct tm date = {.tm_year = 126, .tm_mon = 0, .tm_mday = 5};
    printf("%04d-%02d-%02d\n", date.tm_year + 1900, date.tm_mon + 1, date.tm_mday);
    return 0;
}
