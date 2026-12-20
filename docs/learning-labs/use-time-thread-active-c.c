#include <stdio.h>
#include <time.h>

int main(void) {
#ifdef TIME_THREAD_ACTIVE
    struct timespec value;
    int result = timespec_get(&value, TIME_THREAD_ACTIVE);
    puts(result == TIME_THREAD_ACTIVE ? "read" : "failed");
#else
    puts("unavailable");
#endif
    return 0;
}
