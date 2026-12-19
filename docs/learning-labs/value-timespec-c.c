#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec value = {.tv_sec = 2, .tv_nsec = 500000000L};
    printf("%ld\n", (long)value.tv_sec * 1000 + value.tv_nsec / 1000000L);
    return 0;
}
