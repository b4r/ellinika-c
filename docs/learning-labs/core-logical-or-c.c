#include <stdio.h>

int main(void) {
    int divisor = 0;
    int ok = divisor != 0 && 84 / divisor == 42;
    if (ok || divisor == 0) puts("checked");
    return 0;
}
