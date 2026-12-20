#include <stdio.h>
#include <errno.h>
#include <wchar.h>

int main(void) {
    mbstate_t state = {0};
    errno = 0;
    size_t count = mbrtowc(NULL, "\xff", 1, &state);
    if (count == (size_t)-1 && errno == EILSEQ)
        puts("invalid");
    else
        puts("accepted or incomplete");
    return 0;
}
