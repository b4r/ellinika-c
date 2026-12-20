#include <stdio.h>
#include <limits.h>

int main(void) {
#ifdef __STDC_VERSION_LIMITS_H__
    puts(__STDC_VERSION_LIMITS_H__ >= 202311L ? "C23 or later" : "earlier");
#else
    puts("unavailable");
#endif
    return 0;
}
