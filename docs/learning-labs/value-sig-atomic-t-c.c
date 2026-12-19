#include <stdio.h>
#include <signal.h>

int main(void) {
    volatile sig_atomic_t flag = 0;
    flag = 1;
    printf("%d\n", (int)flag);
    return 0;
}
