#include <stdio.h>
#include <time.h>
int main(void) {
    time_t now = time(NULL);
    struct tm result;
    if (!(now != (time_t)-1 && localtime_r(&now, &result) == &result)) return 1;
    puts("ok");
    return 0;
}
