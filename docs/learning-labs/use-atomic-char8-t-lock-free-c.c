#include <stdio.h>
#include <stdatomic.h>

int main(void) {
#ifdef ATOMIC_CHAR8_T_LOCK_FREE
    int mode = ATOMIC_CHAR8_T_LOCK_FREE;
    puts(mode == 2 ? "always" : mode == 1 ? "sometimes" : "never");
#else
    puts("unavailable");
#endif
    return 0;
}
