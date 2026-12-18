#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_flag f = ATOMIC_FLAG_INIT;
    atomic_flag_test_and_set(&f);
    atomic_flag_clear_explicit(&f, memory_order_release);
    if (atomic_flag_test_and_set(&f)) return 1;
    puts("ok");
    return 0;
}
