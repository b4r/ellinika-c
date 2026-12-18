#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    atomic_store(&a, 8);
    if (!(atomic_load(&a) == 8)) return 1;
    puts("ok");
    return 0;
}
