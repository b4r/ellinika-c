#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_bool flag = 0;
    atomic_store(&flag, 1);
    printf("%d\n", (int)atomic_load(&flag));
    return 0;
}
