#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef PRIB16
    uint16_t value = 42;
    printf("%#" PRIB16 "\n", value);
#else
    puts("unavailable");
#endif
    return 0;
}
