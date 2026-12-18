#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    atomic_store_explicit(&a, 8, memory_order_release);
    if (!(atomic_load(&a) == 8)) return 1;
    puts("ok");
    return 0;
}
