#include <stdio.h>
#include <signal.h>

int main(void) {
    if (signal(SIGINT, SIG_IGN) == SIG_ERR) return 1;
    puts("ready");
    return 0;
}
