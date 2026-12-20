#include <stdio.h>
#include <time.h>

int main(void) {
#ifdef TIME_MONOTONIC
    struct timespec value;
    int result = timespec_get(&value, TIME_MONOTONIC);
    puts(result == TIME_MONOTONIC ? "read" : "failed");
#else
    puts("unavailable");
#endif
    return 0;
}
