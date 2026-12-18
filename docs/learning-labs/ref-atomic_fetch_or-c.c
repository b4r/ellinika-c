#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    int old = atomic_fetch_or(&a, 3);
    if (!(old == 5 && atomic_load(&a) == 7)) return 1;
    puts("ok");
    return 0;
}
