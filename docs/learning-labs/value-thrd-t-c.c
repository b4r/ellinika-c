#include <stdio.h>
#include <threads.h>

int main(void) {
    thrd_t first = thrd_current();
    printf("%d\n", thrd_equal(first, thrd_current()) != 0);
    return 0;
}
