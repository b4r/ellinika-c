#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least32_t reading = -7;
    reading += 2;
    printf("%jd\n", (intmax_t)reading);
    return 0;
}
