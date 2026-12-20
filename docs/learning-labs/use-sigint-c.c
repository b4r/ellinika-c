#include <stdio.h>
#include <signal.h>

int main(void) {
    puts(SIGINT > 0 ? "yes" : "no");
    return 0;
}
