#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
int main(void) {
#if defined(__STDC_LIB_EXT1__)
    size_t n = strerrorlen_s(EDOM);
    char *text = malloc(n + 1);
    if (!text) return 1;
    int ok = !strerror_s(text, n + 1, EDOM) && strlen(text) == n;
    free(text);
    printf("%d\n", ok);
#else
    puts("Annex K unavailable");
#endif
}
