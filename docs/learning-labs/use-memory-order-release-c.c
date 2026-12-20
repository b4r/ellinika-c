#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_int value = 42;
    atomic_store_explicit(&value, 42, memory_order_release);
    printf("%d\n", atomic_load(&value));
    return 0;
}
