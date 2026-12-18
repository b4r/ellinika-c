#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    puts(atomic_is_lock_free(&a) ? "lock-free" : "locked");
    return 0;
}
