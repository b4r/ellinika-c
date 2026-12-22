#include <stdio.h>

int main(void) {
#ifndef LIMIT
#define LIMIT 42
#endif
#ifdef LIMIT
#if defined(LIMIT) && LIMIT > 0
    printf("%d\n", LIMIT);
#endif
#endif
    return 0;
}
