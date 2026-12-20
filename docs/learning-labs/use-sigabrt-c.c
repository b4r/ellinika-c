#include <stdio.h>
#include <signal.h>

int main(void) {
    puts(SIGABRT > 0 ? "yes" : "no");
    return 0;
}
