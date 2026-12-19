#include <stdio.h>
#include <threads.h>
#include <stddef.h>

int main(void) {
    mtx_t lock;
    if (mtx_init(&lock, mtx_plain) != thrd_success) return 1;
    mtx_destroy(&lock);
    puts("ok");
    return 0;
}
