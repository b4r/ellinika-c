#include <stdio.h>
#include <time.h>
int main(void) {
    struct tm d = {.tm_year = 124, .tm_mon = 0, .tm_mday = 1, .tm_isdst = -1};
    time_t t = mktime(&d);
    if (t == (time_t)-1) return 1;
    if (!(asctime(&d) != NULL)) return 1;
    puts("ok");
    return 0;
}
