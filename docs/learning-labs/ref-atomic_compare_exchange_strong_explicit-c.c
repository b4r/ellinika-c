#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    int n = 4;
    if (!(!atomic_compare_exchange_strong_explicit(&a, &n, 8, memory_order_acq_rel, memory_order_acquire) && n == 5 && atomic_load(&a) == 5)) return 1;
    puts("ok");
    return 0;
}
