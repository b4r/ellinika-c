#include <stdio.h>

int main(void) {
#ifdef _PRINTF_NAN_LEN_MAX
    puts(_PRINTF_NAN_LEN_MAX > 0 ? "yes" : "no");
#else
    puts("unavailable");
#endif
    return 0;
}
