#include <stdio.h>
#include <stdlib.h>

_Noreturn static void finish(void) {
    puts("done");
    exit(0);
}

int main(void) {
    finish();
    return 0;
}
