#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_int count = 6;
    memory_order order = memory_order_relaxed;
    printf("%d\n", atomic_load_explicit(&count, order));
    return 0;
}
