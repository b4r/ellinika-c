#include <stdio.h>
#include <threads.h>
#include <stddef.h>

int main(void) {
    tss_t key;
    if (tss_create(&key, NULL) != thrd_success) return 1;
    tss_delete(key);
    puts("ok");
    return 0;
}
