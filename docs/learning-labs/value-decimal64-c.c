#include <stdio.h>

int main(void) {
    _Decimal64 amount = 0.10DD + 0.20DD;
    printf("%d\n", amount == 0.30DD);
    return 0;
}
