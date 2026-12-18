#include <stdio.h>
#include <signal.h>
static volatile sig_atomic_t seen;
static void mark(int n) { (void)n; seen = 1; }
int main(void) {
    if (signal(SIGINT, mark) == SIG_ERR) return 1;
    if (raise(SIGINT) || !seen) return 1;
    puts("ok");
    return 0;
}
