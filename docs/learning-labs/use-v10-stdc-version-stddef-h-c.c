#include <stdio.h>
#include <stddef.h>

int main(void) {
#ifdef __STDC_VERSION_STDDEF_H__
    puts(__STDC_VERSION_STDDEF_H__ >= 202311L ? "C23 or later" : "earlier");
#else
    puts("unavailable");
#endif
    return 0;
}
