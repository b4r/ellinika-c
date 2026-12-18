#include <stdio.h>
#include <threads.h>
int main(void) {
    if (!(thrd_equal(thrd_current(), thrd_current()))) return 1;
    puts("ok");
    return 0;
}
