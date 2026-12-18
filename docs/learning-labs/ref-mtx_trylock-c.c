#include <stdio.h>
#include <threads.h>
#include <time.h>
int main(void) {
    mtx_t m;
    if (mtx_init(&m, mtx_plain) != thrd_success) return 1;
    if (mtx_trylock(&m) != thrd_success) return 1;
    if (mtx_unlock(&m) != thrd_success) return 1;
    mtx_destroy(&m);
    puts("ok");
    return 0;
}
