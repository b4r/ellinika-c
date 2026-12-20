#include <stdio.h>
#include <time.h>

int main(void) {
#ifdef TIME_ACTIVE
    struct timespec value;
    int result = timespec_get(&value, TIME_ACTIVE);
    puts(result == TIME_ACTIVE ? "read" : "failed");
#else
    puts("unavailable");
#endif
    return 0;
}
