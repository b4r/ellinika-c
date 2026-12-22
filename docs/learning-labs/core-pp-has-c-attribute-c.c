#include <stdio.h>

int main(void) {
#ifdef __has_c_attribute
#if __has_c_attribute(maybe_unused)
    [[maybe_unused]] int marker = 0;
#endif
#endif
    puts("ok");
    return 0;
}
