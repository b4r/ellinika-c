#include <stdio.h>
#include <threads.h>
#include <stddef.h>

int main(void) {
    cnd_t ready;
    if (cnd_init(&ready) != thrd_success) return 1;
    cnd_destroy(&ready);
    puts("ok");
    return 0;
}
