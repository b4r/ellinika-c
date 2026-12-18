#include <stdio.h>
#include <stdlib.h>
int main(void) {
    if (!(atoll("42") == 42)) return 1;
    puts("ok");
    return 0;
}
