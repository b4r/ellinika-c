#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
int main(void) {
#if defined(__STDC_LIB_EXT1__)
    char dst[] = "042";
    if (memmove_s(dst, sizeof dst, dst + 1, 3)) return 1;
    puts(dst);
#else
    puts("Annex K unavailable");
#endif
}
