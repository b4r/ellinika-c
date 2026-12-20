#include <stdio.h>
#include <inttypes.h>

int main(void) {
#ifdef __STDC_VERSION_INTTYPES_H__
    puts(__STDC_VERSION_INTTYPES_H__ >= 202311L ? "C23 or later" : "earlier");
#else
    puts("unavailable");
#endif
    return 0;
}
