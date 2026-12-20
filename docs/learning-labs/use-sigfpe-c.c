#include <stdio.h>
#include <signal.h>

int main(void) {
    puts(SIGFPE > 0 ? "yes" : "no");
    return 0;
}
