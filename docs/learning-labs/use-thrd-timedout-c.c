#include <stdio.h>
#include <threads.h>
#include <time.h>

int main(void) {
    struct timespec deadline;
    if (!timespec_get(&deadline, TIME_UTC)) return 1;
    mtx_t lock;
    if (mtx_init(&lock, mtx_timed) != thrd_success) return 1;
    int status = mtx_timedlock(&lock, &deadline);
    if (status == thrd_timedout) puts("unavailable");
    else if (status == thrd_success) {
        puts("locked");
        mtx_unlock(&lock);
    } else puts("error");
    mtx_destroy(&lock);
    return 0;
}
