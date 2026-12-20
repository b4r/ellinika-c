#include <stdio.h>
#include <threads.h>

int main(void) {
    mtx_t value;
    if (mtx_init(&value, mtx_recursive) != thrd_success) return 1;
    puts("ready");
    mtx_destroy(&value);
    return 0;
}
