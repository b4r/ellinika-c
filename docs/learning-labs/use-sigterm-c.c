#include <stdio.h>
#include <signal.h>

int main(void) {
    puts(SIGTERM > 0 ? "yes" : "no");
    return 0;
}
