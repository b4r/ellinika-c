#include <stdio.h>
#include <string.h>

int main(void) {
#ifdef __STDC_VERSION_STRING_H__
    puts(__STDC_VERSION_STRING_H__ >= 202311L ? "C23 or later" : "earlier");
#else
    puts("unavailable");
#endif
    return 0;
}
