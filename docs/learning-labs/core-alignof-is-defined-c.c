#include <stdio.h>
#include <stdalign.h>

int main(void) {
#if defined(__alignas_is_defined) && defined(__alignof_is_defined)
    alignas(double) unsigned char storage[sizeof(double)];
    puts(alignof(double) > 0 && sizeof storage == sizeof(double) ? "ready" : "bad");
#else
    puts("no macros");
#endif
    return 0;
}
