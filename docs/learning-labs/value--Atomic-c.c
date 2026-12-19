#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    _Atomic int count = 3;
    atomic_fetch_add(&count, 2);
    printf("%d\n", atomic_load(&count));
    return 0;
}
