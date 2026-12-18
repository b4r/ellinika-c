#include <stdio.h>
#include <threads.h>
int main(void) {
    thrd_yield();
    puts("ok");
    return 0;
}
