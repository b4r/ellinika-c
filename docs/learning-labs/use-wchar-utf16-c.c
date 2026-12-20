#include <stdio.h>
#include <wchar.h>

int main(void) {
#if WCHAR_UTF16
    puts("UTF-16");
#else
    puts("not advertised");
#endif
    return 0;
}
