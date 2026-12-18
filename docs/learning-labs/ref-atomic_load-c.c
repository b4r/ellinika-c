#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int a = 5;
    if (!(atomic_load(&a) == 5)) return 1;
    puts("ok");
    return 0;
}
