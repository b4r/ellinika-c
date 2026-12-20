#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_flag flag = ATOMIC_FLAG_INIT;
    puts(atomic_flag_test_and_set(&flag) ? "set" : "clear");
    return 0;
}
