#include <stdio.h>
#include <threads.h>
#include <time.h>
static mtx_t m;
static cnd_t cv;
static int ready;
static int worker(void *p) {
    (void)p;
    if (mtx_lock(&m) != thrd_success) return 1;
    ready = 1;
    int rc = cnd_broadcast(&cv);
    if (mtx_unlock(&m) != thrd_success) return 1;
    return rc == thrd_success ? 0 : 1;
}
int main(void) {
    thrd_t t;
    int result;
    if (mtx_init(&m, mtx_plain) != thrd_success) return 1;
    if (cnd_init(&cv) != thrd_success) return 1;
    if (mtx_lock(&m) != thrd_success) return 1;
    if (thrd_create(&t, worker, NULL) != thrd_success) return 1;
    while (!ready) {
        if (cnd_wait(&cv, &m) != thrd_success) return 1;
    }
    if (mtx_unlock(&m) != thrd_success) return 1;
    if (thrd_join(t, &result) != thrd_success || result) return 1;
    cnd_destroy(&cv);
    mtx_destroy(&m);
    puts("ok");
    return 0;
}
