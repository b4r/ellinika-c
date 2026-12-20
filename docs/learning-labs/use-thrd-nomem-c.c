#include <stdio.h>
#include <threads.h>

static int task(void *arg) { (void)arg; return 42; }

int main(void) {
    thrd_t worker;
    int status = thrd_create(&worker, task, NULL);
    if (status == thrd_nomem) puts("out of memory");
    else puts("other status");
    if (status == thrd_success)
        thrd_join(worker, NULL);
    return 0;
}
