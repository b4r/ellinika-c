#include <stdio.h>
#include <threads.h>
int main(void) {
    tss_t key;
    int v = 7;
    if (tss_create(&key, NULL) != thrd_success) return 1;
    if (tss_set(key, &v) != thrd_success) return 1;
    if (tss_get(key) != &v) return 1;
    tss_delete(key);
    puts("ok");
    return 0;
}
