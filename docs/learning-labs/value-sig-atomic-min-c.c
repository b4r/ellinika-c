#include <stdio.h>
#include <stdint.h>
#include <signal.h>

int main(void) {
    sig_atomic_t value = SIG_ATOMIC_MIN + 1;
    if (value > SIG_ATOMIC_MIN) --value;
    puts(value == SIG_ATOMIC_MIN ? "at limit" : "above");
    return 0;
}
