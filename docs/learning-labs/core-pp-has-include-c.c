#include <stdio.h>

int main(void) {
#ifdef __has_include
#if __has_include(<stddef.h>)
#include <stddef.h>
#define DEMO_OK 1
#endif
#endif
#ifdef DEMO_OK
    puts("found");
#else
    puts("no probe");
#endif
    return 0;
}
