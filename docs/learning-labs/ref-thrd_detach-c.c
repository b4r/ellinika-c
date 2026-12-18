#include <stdio.h>
#include <threads.h>
static int worker(void *p) {
    (void)p;
    return 7;
}
int main(void) {
    thrd_t t;
    if (thrd_create(&t, worker, NULL) != thrd_success) return 1;
    if (thrd_detach(t) != thrd_success) return 1;
    puts("ok");
    return 0;
}
