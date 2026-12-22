#include <stdio.h>

int main(void) {
#define SECOND 1
#if 0
    puts("first");
#elifdef SECOND
    puts("second");
#elifndef THIRD
    puts("fallback");
#endif
    return 0;
}
