#include <stdio.h>

int main(void) {
    enum Mode { idle, ready, busy };
    enum Mode state = ready;
    printf("%d\n", state == ready);
    return 0;
}
