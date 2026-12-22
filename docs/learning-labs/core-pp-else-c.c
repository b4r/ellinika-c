#include <stdio.h>

int main(void) {
#define LEVEL 2
#if LEVEL == 1
    puts("one");
#elif LEVEL == 2
    puts("two");
#else
    puts("other");
#endif
    return 0;
}
