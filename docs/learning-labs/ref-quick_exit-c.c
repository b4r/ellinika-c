#include <stdio.h>
#include <stdlib.h>
static void done(void) {
    puts("ok");
    fflush(stdout);
}
int main(void) {
    if (at_quick_exit(done) != 0) return 1;
    quick_exit(EXIT_SUCCESS);
    return 0;
}
