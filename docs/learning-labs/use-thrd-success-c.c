#include <stdio.h>
#include <threads.h>

static int task(void *arg) { (void)arg; return 42; }

int main(void) {
    thrd_t worker;
    int status = thrd_create(&worker, task, NULL);
    if (status != thrd_success) return 1;
    int result;
    if (thrd_join(worker, &result) != thrd_success) return 1;
    printf("%d\n", result);
    return 0;
}
