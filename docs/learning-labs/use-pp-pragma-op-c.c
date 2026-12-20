#include <stdio.h>

int main(void) {
#if defined(__GNUC__)
    _Pragma("GCC diagnostic push")
    _Pragma("GCC diagnostic pop")
#endif
    puts("done");
    return 0;
}
