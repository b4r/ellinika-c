#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
int main(void) {
#if defined(__STDC_LIB_EXT1__)
    char dst[4] = "4";
    if (strncat_s(dst, sizeof dst, "2x", 1)) return 1;
    puts(dst);
#else
    puts("Annex K unavailable");
#endif
}
