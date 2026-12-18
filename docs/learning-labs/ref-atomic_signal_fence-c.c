#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_signal_fence(memory_order_seq_cst);
    puts("ok");
    return 0;
}
