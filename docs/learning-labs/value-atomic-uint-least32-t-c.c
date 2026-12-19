#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    atomic_uint_least32_t count = 3;
    atomic_fetch_add(&count, 2);
    printf("%d\n", (int)atomic_load(&count));
    return 0;
}
