#include <stdio.h>
#include <signal.h>

int main(void) {
    puts(SIGILL > 0 ? "yes" : "no");
    return 0;
}
