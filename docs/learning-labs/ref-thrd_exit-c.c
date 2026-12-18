#include <stdio.h>
#include <threads.h>
static int worker(void *p) {
    (void)p;
    thrd_exit(7);
}
int main(void) {
    thrd_t t;
    if (thrd_create(&t, worker, NULL) != thrd_success) return 1;
    int v;
    if (thrd_join(t, &v) != thrd_success || v != 7) return 1;
    puts("ok");
    return 0;
}
