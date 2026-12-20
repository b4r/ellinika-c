#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_int value = 42;
    printf("%d\n", atomic_load_explicit(&value, memory_order_consume));
    return 0;
}
