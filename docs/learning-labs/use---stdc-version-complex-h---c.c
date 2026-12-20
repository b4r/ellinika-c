#include <stdio.h>
#include <complex.h>

int main(void) {
#ifdef __STDC_VERSION_COMPLEX_H__
    puts(__STDC_VERSION_COMPLEX_H__ >= 202311L ? "C23 or later" : "earlier");
#else
    puts("unavailable");
#endif
    return 0;
}
