#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_int value = 41;
    int result = atomic_fetch_add_explicit(&value, 1, memory_order_acq_rel);
    printf("%d\n", result + 1);
    return 0;
}
