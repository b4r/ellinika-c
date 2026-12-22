#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
noreturn void finish(void) { puts("done"); exit(0); }

int main(void) {
    finish();
    return 0;
}
