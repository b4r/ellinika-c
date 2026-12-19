#include <stdio.h>

int main(void) {
    static _Thread_local int count = 0;
    ++count;
    printf("%d\n", count);
    return 0;
}
