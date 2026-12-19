#include <stdio.h>

int main(void) {
    _Decimal128 amount = 0.10DL + 0.20DL;
    printf("%d\n", amount == 0.30DL);
    return 0;
}
