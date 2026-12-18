#include <stdio.h>
#include <stdatomic.h>
int main(void) {
    if (!(kill_dependency(7) == 7)) return 1;
    puts("ok");
    return 0;
}
