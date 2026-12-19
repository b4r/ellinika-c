#include <stdio.h>
#include <limits.h>

int main(void) {
    _Static_assert(CHAR_BIT >= 8, "byte too narrow");
    puts("ok");
    return 0;
}
