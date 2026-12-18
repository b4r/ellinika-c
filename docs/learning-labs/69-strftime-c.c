#include <stdio.h>
#include <time.h>
int main(void) {
    struct tm t = {0}; t.tm_year = 124; t.tm_mon = 0; t.tm_mday = 2;
    char out[32];
    if (strftime(out, sizeof out, "%Y-%m-%d", &t) == 0) return 1;
    puts(out);
}
