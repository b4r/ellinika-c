#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
int main(void) {
#if defined(__STDC_LIB_EXT1__)
    const char src[] = "42";
    char dst[8];
    if (memcpy_s(dst, sizeof dst, src, sizeof src)) return 1;
    puts(dst);
#else
    puts("Annex K unavailable");
#endif
}
