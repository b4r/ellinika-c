#include <stdio.h>
#include <time.h>
int main(void) {
    struct timespec t;
    if (!(timespec_getres(&t, TIME_UTC) == TIME_UTC && t.tv_nsec >= 0 && t.tv_nsec < 1000000000L)) return 1;
    puts("ok");
    return 0;
}
