#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a;
    atomic_init(&a, 7);
    if (!(atomic_load(&a) == 7)) return 1;
    puts("ok");
    return 0;
}
