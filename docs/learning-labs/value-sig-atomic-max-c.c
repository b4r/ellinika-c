#include <stdio.h>
#include <stdint.h>
#include <signal.h>

int main(void) {
    sig_atomic_t value = SIG_ATOMIC_MAX;
    if (value < SIG_ATOMIC_MAX) ++value;
    puts(value == SIG_ATOMIC_MAX ? "at limit" : "advanced");
    return 0;
}
