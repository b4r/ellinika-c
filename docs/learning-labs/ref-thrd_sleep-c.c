#include <stdio.h>
#include <threads.h>
#include <time.h>
int main(void) {
    struct timespec t = { .tv_nsec = 1000000 };
    if (!(thrd_sleep(&t, NULL) == 0)) return 1;
    puts("ok");
    return 0;
}
