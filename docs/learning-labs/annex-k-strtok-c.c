#define __STDC_WANT_LIB_EXT1__ 1
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
int main(void) {
#if defined(__STDC_LIB_EXT1__)
    char buf[] = "4,2";
    rsize_t left = sizeof buf;
    char *state = NULL;
    char *a = strtok_s(buf, &left, ",", &state);
    char *b = strtok_s(NULL, &left, ",", &state);
    if (!a || !b) return 1;
    printf("%s%s\n", a, b);
#else
    puts("Annex K unavailable");
#endif
}
