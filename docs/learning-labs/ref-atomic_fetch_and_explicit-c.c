#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    int old = atomic_fetch_and_explicit(&a, 3, memory_order_seq_cst);
    if (!(old == 5 && atomic_load(&a) == 1)) return 1;
    puts("ok");
    return 0;
}
