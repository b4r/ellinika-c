#include <stdio.h>

int main(void) {
    _Decimal32 amount = 0.10DF + 0.20DF;
    printf("%d\n", amount == 0.30DF);
    return 0;
}
