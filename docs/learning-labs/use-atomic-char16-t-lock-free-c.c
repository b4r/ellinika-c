#include <stdio.h>
#include <stdatomic.h>

int main(void) {
    int mode = ATOMIC_CHAR16_T_LOCK_FREE;
    puts(mode == 2 ? "always" : mode == 1 ? "sometimes" : "never");
    return 0;
}
