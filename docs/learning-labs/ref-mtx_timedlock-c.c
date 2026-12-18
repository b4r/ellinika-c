#include <stdio.h>
#include <threads.h>
#include <time.h>
int main(void) {
    mtx_t m;
    struct timespec end;
    if (!timespec_get(&end, TIME_UTC)) return 1;
    end.tv_sec += 5;
    if (mtx_init(&m, mtx_timed) != thrd_success) return 1;
    if (mtx_timedlock(&m, &end) != thrd_success) return 1;
    if (mtx_unlock(&m) != thrd_success) return 1;
    mtx_destroy(&m);
    puts("ok");
    return 0;
}
