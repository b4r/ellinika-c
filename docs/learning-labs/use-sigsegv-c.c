#include <stdio.h>
#include <signal.h>

int main(void) {
    puts(SIGSEGV > 0 ? "yes" : "no");
    return 0;
}
