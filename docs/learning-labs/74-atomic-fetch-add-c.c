#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    atomic_int count = 5;
    int old = atomic_fetch_add(&count, 3);
    printf("old: %d, new: %d\n", old, atomic_load(&count));
    return 0;
}
