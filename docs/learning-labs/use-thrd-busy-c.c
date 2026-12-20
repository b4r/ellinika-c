#include <stdio.h>
#include <threads.h>
#include <time.h>

int main(void) {
    mtx_t lock;
    if (mtx_init(&lock, mtx_plain) != thrd_success) return 1;
    int status = mtx_trylock(&lock);
    if (status == thrd_busy) puts("unavailable");
    else if (status == thrd_success) {
        puts("locked");
        mtx_unlock(&lock);
    } else puts("error");
    mtx_destroy(&lock);
    return 0;
}
