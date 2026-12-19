#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_flag flag = ATOMIC_FLAG_INIT;
    int first = atomic_flag_test_and_set(&flag);
    int last = atomic_flag_test_and_set(&flag);
    printf("%d %d\n", first, last);
    return 0;
}
