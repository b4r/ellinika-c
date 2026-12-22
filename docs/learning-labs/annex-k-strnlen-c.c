#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
int main(void) {
#if defined(__STDC_LIB_EXT1__)
    const char s[2] = {'4', '2'};
    printf("%zu\n", strnlen_s(s, sizeof s));
#else
    puts("Annex K unavailable");
#endif
}
