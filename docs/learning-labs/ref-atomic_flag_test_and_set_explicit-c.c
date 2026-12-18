#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_flag f = ATOMIC_FLAG_INIT;
    if (!(!atomic_flag_test_and_set_explicit(&f, memory_order_acquire) && atomic_flag_test_and_set_explicit(&f, memory_order_acquire))) return 1;
    puts("ok");
    return 0;
}
