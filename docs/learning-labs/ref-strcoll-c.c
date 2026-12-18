#include <stdio.h>
#include <string.h>
int main(void) {
    if (!(strcoll("a", "b") < 0)) return 1;
    puts("ok");
    return 0;
}
